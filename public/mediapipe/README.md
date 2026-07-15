The WebAssembly runtime is copied from @mediapipe/tasks-vision during npm install.
The Face Landmarker model is downloaded here by scripts/prepare-mediapipe.mjs
when network access permits. The application otherwise uses Google's official
model URL at runtime.
