package gl.asses;

import com.google.mediapipe.formats.proto.LandmarkProto;
import com.google.mlkit.vision.common.PointF3D;

public class PointF3DUtils {
    public static <T extends PointF3D> PointF3D sub(T a, T b) {
        float dx = a.getX() - b.getX();
        float dy = a.getY() - b.getY();
        float dz = a.getZ() - b.getZ();
        return PointF3D.from(dx, dy, dz);
    }

    public static <T extends LandmarkProto.NormalizedLandmark> PointF3D sub(T a, T b) {
        return sub(PointF3D.from(a.getX(), a.getY(), a.getZ()), PointF3D.from(b.getX(), b.getY(), b.getZ()));
    }

    public static float norm(PointF3D p) {
        return (float) Math.sqrt(p.getX() * p.getX() + p.getY() * p.getY() + p.getZ() * p.getZ());
    }

    public static PointF3D div(PointF3D p, float c) {
        return PointF3D.from(p.getX() / c, p.getY() / c, p.getZ() / c);
    }
}
