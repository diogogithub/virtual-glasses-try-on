public class LibRay {
  static {
    System.loadLibrary("ray");
  }
  public static native int init();
  public static native void release();
  public static native void commitScene();
  public static native void disableGeometry(int geoID);
  public static native void enableGeometry(int geoID);
  public static native void removeGeometry(int geoID);
  public static native void commitGeometry(int geoID);

  public static native void transformGeometry(float[] base, float[] target, float s, float rx, float ry, float rz, float tx, float ty, float tz);
  public static native int initGeometry(float[] vertices, int[] indices);
  public static native int run(int height, int width, int geoID);
  public static native int getPosition(int index);
  public static native int getDistance(int index);
}

