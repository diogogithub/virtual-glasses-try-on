#include <embree4/rtcore.h>
#include <stdio.h>
#include <limits>
#include <cstring> // memcpy
#include <cstdlib> // malloc
#include <cmath>
#define uint unsigned int

struct Array {
  uint size;
  uint* pos;
  float* dis;
};
// to store ray-hit results
static uint*  hit_list = NULL;
static float* dis_list = NULL;
static uint   arr_size = 0;

extern "C"  int init();
extern "C" uint initGeometry(float* vertices, uint* indices, uint nv, uint ni);
extern "C" void transformGeometry(float* base, float* target, uint nv, float s, float rx, float ry, float rz, float tx, float ty, float tz);
extern "C" void disableGeometry(uint geoID);
extern "C" void enableGeometry(uint geoID);
extern "C" void removeGeometry(uint geoID);
extern "C" void commitGeometry(uint geoID);
extern "C" void commitScene();
extern "C" void release();
extern "C" Array run(uint minX, uint minY, uint maxX, uint maxY, uint geomID);

#ifdef JNI
// https://stackoverflow.com/a/27222076
#define CAT(x, y) CAT_(x, y)
#define CAT_(x, y) x ## y

#define PREFIX(name) CAT(Java_phablulo_tryon_mp_LibRay_, name)
// jni bindings
#include <jni.h>
extern "C" JNIEXPORT  int JNICALL PREFIX(init)(JNIEnv* env, jclass);
extern "C" JNIEXPORT  int JNICALL PREFIX(initGeometry)(JNIEnv* env, jclass, jfloatArray vertices, jintArray indices);
extern "C" JNIEXPORT void JNICALL PREFIX(transformGeometry)(JNIEnv* env, jclass, jfloatArray base, jfloatArray target, float s, float rx, float ry, float rz, float tx, float ty, float tz);
extern "C" JNIEXPORT void JNICALL PREFIX(commitScene)(JNIEnv* env, jclass);
extern "C" JNIEXPORT void JNICALL PREFIX(disableGeometry)(JNIEnv* env, jclass, int geoID);
extern "C" JNIEXPORT void JNICALL PREFIX(enableGeometry)(JNIEnv* env, jclass, int geoID);
extern "C" JNIEXPORT void JNICALL PREFIX(removeGeometry)(JNIEnv* env, jclass, int geoID);
extern "C" JNIEXPORT void JNICALL PREFIX(commitGeometry)(JNIEnv* env, jclass, int geoID);
extern "C" JNIEXPORT void JNICALL PREFIX(release)(JNIEnv* env, jclass);
extern "C" JNIEXPORT  int JNICALL PREFIX(run)(JNIEnv* env, jclass, uint minX, uint minY, uint maxX, uint maxY, uint geomID);
extern "C" JNIEXPORT  int JNICALL PREFIX(getPosition)(JNIEnv* env, jclass, int index);
extern "C" JNIEXPORT  int JNICALL PREFIX(getDistance)(JNIEnv* env, jclass, int index);

#include <android/log.h>
#define printf(...) __android_log_print(ANDROID_LOG_DEBUG, "libray.so", __VA_ARGS__);
#endif
