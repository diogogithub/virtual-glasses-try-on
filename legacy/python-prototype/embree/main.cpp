#include "main.h"

static RTCDevice device;
static RTCScene scene;

void errorFunction(void* userPtr, enum RTCError error, const char* str) {
  printf("error %d: %s\n", error, str);
}

// returns 0 if success
int init() {
  device = rtcNewDevice(NULL);
  if (!device) {
    return rtcGetDeviceError(NULL);
  }
  rtcSetDeviceErrorFunction(device, errorFunction, NULL);

  scene = rtcNewScene(device);
  return 0;
}
uint initGeometry(float* vertices, uint* indices, uint nv, uint ni) {
  RTCGeometry geom = rtcNewGeometry(device, RTC_GEOMETRY_TYPE_TRIANGLE);
  rtcSetSharedGeometryBuffer(
    geom, RTC_BUFFER_TYPE_VERTEX, 0, RTC_FORMAT_FLOAT3,
    vertices, 0,
    3*sizeof(float), nv
  );
  rtcSetSharedGeometryBuffer(
    geom, RTC_BUFFER_TYPE_INDEX, 0, RTC_FORMAT_UINT3,
    indices, 0,
    3*sizeof(uint), ni
  );
  rtcCommitGeometry(geom);
  uint geoID = rtcAttachGeometry(scene, geom);
  rtcReleaseGeometry(geom);
  return geoID;
}
void transformGeometry(float* base, float* target, uint nv, float sc, float rx, float ry, float rz, float tx, float ty, float tz) {
  // could also receive `uint geoID` instead of `float* target` and do the following:
  // ```cpp
  // RTCGeometry geom = rtcGetGeometry(scene, geoID);
  // float* target = rtcGetGeometryBufferData(geom, RTC_GEOMETRY_TYPE_TRIANGLE, 0);
  // ```
  // then it would be possible to `rtcCommitGeometry(geom)` at the end
  // of this function.
  // But there's no need for that since `commitGeometry` is always called
  // before a `run`.
  nv *= 3;

  float cx = cos(rx); float cy = cos(ry); float cz = cos(rz);
  float sx = sin(rx); float sy = sin(ry); float sz = sin(rz);

  for (uint i = 0; i < nv; i += 3) {
    float x = base[i+0];
    float y = base[i+1];
    float z = base[i+2];

    // order of rotation is z, y, x
    target[i+0] = cy*cz*sc*x + tx + y*(-sz*cx*sc + cz*sc*sx*sy) + z*(-sx*-sz*sc + cx*cz*sc*sy);
    target[i+1] = cy*sc*sz*x + ty + y*(cx*cz*sc + sc*sx*sy*sz) + z*(-sx*cz*sc + cx*sc*sy*sz);
    target[i+2] = -sy*sc*x + cx*cy*sc*z + cy*sc*sx*y + tz;
  }
}
void disableGeometry(uint geoID) {
  RTCGeometry geom = rtcGetGeometry(scene, geoID);
  rtcDisableGeometry(geom);
}
void enableGeometry(uint geoID) {
  RTCGeometry geom = rtcGetGeometry(scene, geoID);
  rtcEnableGeometry(geom);
}
void removeGeometry(uint geoID) {
  rtcDetachGeometry(scene, geoID);
}
void commitGeometry(uint geoID) {
  RTCGeometry geom = rtcGetGeometry(scene, geoID);
  rtcCommitGeometry(geom);
}
void commitScene() {
  rtcCommitScene(scene);
}
void release() {
  rtcReleaseScene(scene);
  rtcReleaseDevice(device);
  free(hit_list);
  free(dis_list);
  hit_list = NULL;
  dis_list = NULL;
}

float castRay(float x, float y, uint geomID) {
  struct RTCRayHit rayhit;
  rayhit.ray.org_x     = x;
  rayhit.ray.org_y     = y;
  rayhit.ray.org_z     = -500.0;
  rayhit.ray.dir_x     = 0;
  rayhit.ray.dir_y     = 0;
  rayhit.ray.dir_z     = 1;
  rayhit.ray.tnear     = 0;
  rayhit.ray.tfar      = std::numeric_limits<float>::infinity();
  rayhit.ray.mask      = -1;
  rayhit.ray.flags     = 0;
  rayhit.hit.geomID    = RTC_INVALID_GEOMETRY_ID;
  rayhit.hit.instID[0] = RTC_INVALID_GEOMETRY_ID;

  rtcIntersect1(scene, &rayhit);
  // infinity if did not hit
  if (rayhit.hit.geomID == geomID) {
    return rayhit.ray.tfar;
  }
  return std::numeric_limits<float>::infinity();
}

Array run(uint minX, uint minY, uint maxX, uint maxY, uint geomID) {
  commitScene();

  uint size = (maxX-minX)*(maxY-minY);
  if (size > arr_size) {
    free(hit_list);
    free(dis_list);
    hit_list = (uint*)malloc(2*size*sizeof(uint));
    dis_list = (float*)malloc(size*sizeof(float));
    arr_size = size;
  }
  uint found = 0;

  float max = -std::numeric_limits<float>::infinity();
  float min =  std::numeric_limits<float>::infinity();
  for (int x = minX; x < maxX; ++x) {
    for (int y = minY; y < maxY; ++y) {
      float dist = castRay((float)x, (float)y, geomID);
      if (dist < std::numeric_limits<float>::infinity()) {
        hit_list[2*found+0] = x;
        hit_list[2*found+1] = y;
        dis_list[found] = dist;
        found += 1;
        if (dist > max) max = dist;
        if (dist < min) min = dist;
      }
    }
  }

  if (found > 0) {
    // distances go 0 to 1
    uint length = max - min;
    if (length > 0) {
      for (uint i = 0; i < found; ++i) {
        dis_list[i] = (dis_list[i] - min) / length;
      }
    }
    else {
      for (uint i = 0; i < found; ++i) {
        dis_list[i] = 0;
      }
    }
  }

  return Array{found, hit_list, dis_list};
}

#ifdef JNI
// Now for JNI stuff. Also, fuck java.
JNIEXPORT  int JNICALL PREFIX(init)(JNIEnv* env, jclass) {
  return init();
}
JNIEXPORT  int JNICALL PREFIX(initGeometry)(JNIEnv* env, jclass, jfloatArray vertices, jintArray indices) {
  int nv = env->GetArrayLength(vertices) / 3;
  int ni = env->GetArrayLength(indices) / 3;
  float* v_p = (float*)env->GetPrimitiveArrayCritical(vertices, 0);
  uint* i_p = (uint*)env->GetPrimitiveArrayCritical(indices, 0);

  int result = initGeometry(v_p, i_p, nv, ni);

  env->ReleasePrimitiveArrayCritical(vertices, v_p, 0);
  env->ReleasePrimitiveArrayCritical(indices, i_p, 0);
  return result;
}
JNIEXPORT void JNICALL PREFIX(transformGeometry)(JNIEnv* env, jclass, jfloatArray base, jfloatArray target, float s, float rx, float ry, float rz, float tx, float ty, float tz) {
  int nv = env->GetArrayLength(base) / 3;
  float* base_p   = (float*)env->GetPrimitiveArrayCritical(base, 0);
  float* target_p = (float*)env->GetPrimitiveArrayCritical(target, 0);
  if (base_p == NULL || target_p == NULL) {
    printf("\n\nOut of memory?\n\n");
    exit(1);
  }

  transformGeometry(base_p, target_p, nv, s, rx, ry, rz, tx, ty, tz);

  env->ReleasePrimitiveArrayCritical(base, base_p, 0);
  env->ReleasePrimitiveArrayCritical(target, target_p, 0);
}
JNIEXPORT void JNICALL PREFIX(release)(JNIEnv* env, jclass) {
  release();
}
JNIEXPORT void JNICALL PREFIX(commitScene)(JNIEnv* env, jclass) {
  commitScene();
}
JNIEXPORT void JNICALL PREFIX(disableGeometry)(JNIEnv* env, jclass, int geoID) {
  disableGeometry(geoID);
}
JNIEXPORT void JNICALL PREFIX(enableGeometry)(JNIEnv* env, jclass, int geoID) {
  enableGeometry(geoID);
}
JNIEXPORT void JNICALL PREFIX(removeGeometry)(JNIEnv* env, jclass, int geoID) {
  removeGeometry(geoID);
}
JNIEXPORT void JNICALL PREFIX(commitGeometry)(JNIEnv* env, jclass, int geoID) {
  commitGeometry(geoID);
}
JNIEXPORT  int JNICALL PREFIX(run)(JNIEnv* env, jclass, uint minX, uint minY, uint maxX, uint maxY, uint geomID) {
  Array result = run(minX, minY, maxX, maxY, geomID);
  return result.size;
}
JNIEXPORT  int JNICALL PREFIX(getPosition)(JNIEnv* env, jclass, int index) {
  return hit_list[index];
}
JNIEXPORT  int JNICALL PREFIX(getDistance)(JNIEnv* env, jclass, int index) {
  return dis_list[index];
}
#endif
