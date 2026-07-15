package gl.asses;

import static java.lang.Math.PI;
import static java.lang.Math.atan2;
import static gl.asses.PointF3DUtils.div;
import static gl.asses.PointF3DUtils.norm;
import static gl.asses.PointF3DUtils.sub;

import com.google.mediapipe.formats.proto.LandmarkProto;
import com.google.mlkit.vision.common.PointF3D;

import java.util.List;

public class GlassesMesh {
    private static final int FOREHEAD = 10;
    private static final int GLABELLA = 8;
    private static final int L_JAW = 58;
    private static final int R_JAW = 288;

    public static float[] getTransform(List<LandmarkProto.NormalizedLandmark> vertices) {
        PointF3D head_horizontal = sub(vertices.get(L_JAW), vertices.get(R_JAW)),
                   head_vertical = sub(vertices.get(FOREHEAD), vertices.get(GLABELLA));
        float head_width = norm(head_horizontal);

        // Normalize these vectors into unit vectors
        head_horizontal = div(head_horizontal, head_width);
        head_vertical   = div(head_vertical, norm(head_vertical));

        float rotationX = (float) (atan2(head_vertical.getZ(), head_vertical.getY()) - PI);
        float rotationY = (float) atan2(head_horizontal.getZ(), head_horizontal.getX());
        float rotationZ = (float) atan2(head_horizontal.getY(), head_horizontal.getX());

        //float translate = glabella - head.vertices[GLABELLA];
        // float scale = head_width / base_width

        float[] result = new float[5];
        //result[0] = scale;
        //result[1] = translate;
        result[2] = rotationX;
        result[3] = rotationY;
        result[4] = rotationZ;
        return result;
    }


}
