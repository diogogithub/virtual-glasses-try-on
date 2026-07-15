import cv2

import mesh
import mp

capture = cv2.VideoCapture(0)
while True:
  successful_capture, image = capture.read()
  if not successful_capture:
    continue
  shape = image.shape
  # image = cv2.resize(image, (shape[1]//2, shape[0]//2)) # for performance

  landmarks = mp.get_landmarks(image)
  if landmarks is not None:
    image = mesh.draw(image, landmarks)

  image = cv2.flip(image, 1)
  # image = cv2.resize(image, (shape[1], shape[0]))
  cv2.imshow('image', image)
  if cv2.waitKey(5) == 27:  # ESC
    break
capture.release()
