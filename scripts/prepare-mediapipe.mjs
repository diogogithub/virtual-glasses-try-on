import { copyFile, mkdir, readdir, rename, rm, stat } from "node:fs/promises";
import { createWriteStream } from "node:fs";
import { dirname, join, resolve } from "node:path";
import { pipeline } from "node:stream/promises";
import { fileURLToPath } from "node:url";

const root = resolve(dirname(fileURLToPath(import.meta.url)), "..");
const sourceWasm = join(root, "node_modules", "@mediapipe", "tasks-vision", "wasm");
const targetDir = join(root, "public", "mediapipe");
const targetWasm = join(targetDir, "wasm");
const modelPath = join(targetDir, "face_landmarker.task");
const modelUrl = "https://storage.googleapis.com/mediapipe-models/face_landmarker/face_landmarker/float16/1/face_landmarker.task";

await mkdir(targetWasm, { recursive: true });
for (const name of await readdir(sourceWasm)) {
  await copyFile(join(sourceWasm, name), join(targetWasm, name));
}

let hasModel = false;
try {
  hasModel = (await stat(modelPath)).size > 1_000_000;
} catch {}

if (!hasModel) {
  try {
    const response = await fetch(modelUrl);
    if (!response.ok || !response.body) throw new Error(`HTTP ${response.status}`);
    const temporary = `${modelPath}.download`;
    await rm(temporary, { force: true });
    await pipeline(response.body, createWriteStream(temporary));
    if ((await stat(temporary)).size <= 1_000_000) throw new Error("downloaded file is too small");
    await rename(temporary, modelPath);
    console.log("Downloaded the MediaPipe Face Landmarker model.");
  } catch (error) {
    await rm(`${modelPath}.download`, { force: true });
    console.warn(`Could not bundle the Face Landmarker model (${error instanceof Error ? error.message : error}). The app will use Google's official model URL at runtime.`);
  }
}
