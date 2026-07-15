# Privacy

Virtual Glasses Try-On performs face landmark detection on the user's device.

- Camera frames are not uploaded.
- No backend or remote inference API is used.
- No image, video, face landmark, biometric template, or calibration value is
  stored by the application.
- No analytics, advertising, tracking pixel, account system, cookie, or cloud
  database is included.
- Stopping the camera or leaving the page releases the active camera tracks.

The Android application requests camera access solely to provide the live
try-on. Internet permission is retained for normal WebView operation and future
web deployments, but the bundled release assets do not require a network
connection.
