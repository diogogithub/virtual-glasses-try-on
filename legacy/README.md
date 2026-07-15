# Original prototypes

These folders preserve the source that established the project's behavior and
geometry:

- `python-prototype/` is the OpenCV/MediaPipe/Embree desktop experiment. Its
  `mesh.py` calculates head scale and X/Y/Z rotations from landmarks 10, 8, 58
  and 288, then aligns the glasses mesh and handles occlusion.
- `android-mediapipe-prototype/` is the native MediaPipe experiment. Its
  `GlassesMesh.java` and `PointF3DUtils.java` contain the corresponding head
  vector and angle calculations.

The current application at the repository root reimplements that behavior in a
single web engine so the browser, PWA and Android application share the same
tracking and rendering code. The old native project is retained for provenance,
not as the release build.
