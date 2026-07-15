# Virtual Glasses Try-On

A real-time virtual glasses try-on built from one web codebase for desktop and
mobile browsers, an installable PWA, and Android through Capacitor. It continues
the original Python/OpenCV/MediaPipe and Android MediaPipe experiments preserved
under [`legacy/`](legacy/).

The application detects the user's face, anchors the selected frame to facial
landmarks, and updates its position, size, roll, yaw, and pitch while the head
moves.

## What is implemented

- Live camera preview with automatic on-device face tracking.
- Glasses placement based on the landmark geometry used by the original work.
- Temporal smoothing to reduce jitter.
- Perspective response to head yaw and pitch.
- Face occlusion: temple arms render behind the face while the rims remain in
  front.
- Four selectable vector frame styles.
- Frame-width and vertical-fit calibration.
- Optional landmark diagnostics.
- Responsive desktop and mobile interface.
- Locally bundled MediaPipe WebAssembly runtime.
- MediaPipe Face Landmarker model downloaded during installation when possible,
  with the official Google-hosted model as a runtime fallback.
- GPU tracking with an automatic CPU fallback for incompatible devices.
- PWA manifest and versioned service worker.
- Capacitor 8 Android project with camera permissions and branded resources.
- GitHub Actions workflows for GitHub Pages and Android debug APK builds.

## Tracking runtime

The tracker uses landmarks 10, 8, 33, 263, 127, and 356 to estimate head scale,
roll, yaw, pitch, and frame placement. Camera frames stay on the device and are
never sent to an application server.

## Run in a browser

Requirements: Node.js 22 or later.

```bash
npm install
npm run dev
```

Open the localhost address printed by Vite and grant camera permission. Camera
APIs require HTTPS in production; localhost is accepted for development.

`npm install` runs `scripts/prepare-mediapipe.mjs`, which copies the exact
WebAssembly files used by the installed package and attempts to download the
Face Landmarker model into `public/mediapipe/`. If that download is unavailable,
the browser loads the same official model from Google at tracker startup.

## Build the deployable web application

```bash
npm ci
npm run build
```

Deploy the contents of `dist/` to a static HTTPS host. The included GitHub Pages
workflow can publish the build directly.

## Build the Android application

Requirements:

- Node.js 22+
- JDK 21
- Android Studio / Android SDK 36

Then run:

```bash
npm ci
npm run sync:android
npx cap open android
```

From Android Studio, run the app on a device or create a signed bundle with
**Build → Generate Signed Bundle / APK**.

For a command-line debug APK:

```bash
npm run android:debug
```

The debug APK is generated under:

```text
android/app/build/outputs/apk/debug/app-debug.apk
```

## Architecture

```text
src/main.ts + src/styles.css
             │
             ├── Vite production web build → dist/
             ├── browser / installable PWA
             └── Capacitor sync → android/app/src/main/assets/public/
```

## Privacy

There is no account, analytics SDK, backend, upload endpoint, cookie, or local
face database. Camera frames are processed in memory. See
[`PRIVACY.md`](PRIVACY.md).

## Original project lineage

The code in `legacy/python-prototype/mesh.py` computed head scale and rotations
from MediaPipe landmarks and rendered the glasses with Embree occlusion. The
native prototype in `legacy/android-mediapipe-prototype/` reproduced the angle
calculation in `GlassesMesh.java`.

The current implementation translates those ideas into a browser renderer and
adds smoothing, responsive layout, frame selection, model packaging, PWA
support, and a maintained Android wrapper. The compact historical source did not
include the former native Embree binary or OBJ assets; this release does not
depend on them.

## Licence

Project code is MIT licensed. MediaPipe Tasks and the Face Landmarker model are
provided under the applicable Google/MediaPipe third-party terms; see
[`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md).
