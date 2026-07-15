const CACHE = "virtual-glasses-v10";
const CORE = [
  "./",
  "./index.html",
  "./assets/app.js",
  "./assets/app.css",
  "./manifest.webmanifest",
  "./icons/icon-192.png",
  "./icons/icon-512.png",
  "./mediapipe/wasm/vision_wasm_internal.js",
  "./mediapipe/wasm/vision_wasm_internal.wasm",
  "./mediapipe/wasm/vision_wasm_nosimd_internal.js",
  "./mediapipe/wasm/vision_wasm_nosimd_internal.wasm",
  "./mediapipe/wasm/vision_wasm_module_internal.js",
  "./mediapipe/wasm/vision_wasm_module_internal.wasm"
];

self.addEventListener("install", (event) => {
  event.waitUntil(caches.open(CACHE).then((cache) => cache.addAll(CORE)).then(() => self.skipWaiting()));
});

self.addEventListener("activate", (event) => {
  event.waitUntil(caches.keys().then((keys) => Promise.all(keys.filter((key) => key !== CACHE).map((key) => caches.delete(key)))).then(() => self.clients.claim()));
});

self.addEventListener("fetch", (event) => {
  if (event.request.method !== "GET") return;
  event.respondWith(caches.match(event.request).then((cached) => cached || fetch(event.request).then((response) => {
    if (response.ok) {
      const copy = response.clone();
      caches.open(CACHE).then((cache) => cache.put(event.request, copy));
    }
    return response;
  })));
});
