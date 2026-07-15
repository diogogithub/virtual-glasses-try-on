from math import pi, atan2, sin, cos

import numpy as np
from numpy.linalg import norm

from embree import Embree, Mesh

embree = Embree()
head  = Mesh('canonical_face_model.obj', embree)
glass = Mesh('glasses.obj', embree)

# Define reference landmarks for calculating head angles
# https://raw.githubusercontent.com/google/mediapipe/a908d668c730da128dfa8d9f6bd25d519d006692/mediapipe/modules/face_geometry/data/canonical_face_model_uv_visualization.png
FOREHEAD, GLABELLA, L_JAW, R_JAW = 10, 8, 58, 288

# Comparison base, root state
glabella   = head.vertices[GLABELLA].copy()
base_width = norm(head.vertices[L_JAW] - head.vertices[R_JAW])


def get_transform(vertices):
  head_horiz = vertices[L_JAW] - vertices[R_JAW]        # jaw
  head_verti = vertices[FOREHEAD] - vertices[GLABELLA]  # forehead to glabella
  head_width = norm(head_horiz)

  hx,hy,hz = head_horiz[0], head_horiz[1], head_horiz[2]
  vx,vy,vz = head_verti[0], head_verti[1], head_verti[2]
  # first rotation is on Z axis. It's the simplest one:
  rotationZ = atan2(hy, hx)
  sz,cz     = sin(rotationZ), cos(rotationZ)

  # now to calculate rotations on Y we must account for a
  # existing rotation on Z axis. When we rotate around Z,
  # sizes along X and Y axis are affected. If there was
  # no rotation on Z, then we'd do rotationY = atan2(-hz, hx).
  # But since we need to account for the rotation, then we do
  rotationY = atan2(-hz, cz*hx + sz*hy)
  sy,cy     = sin(rotationY), cos(rotationY)

  # same goes for X axis. We need to account for the existing
  # rotations. Without Z, we'd do rotationX = atan2(vz, cz*vy).
  # But since we need to account it, then we do
  rotationX = atan2(vz, cz*vy - sz*vx)

  translate = head.vertices[GLABELLA] - glabella
  scale = head_width / base_width

  return scale, translate, (rotationX, rotationY, rotationZ)


def draw_mesh(image, result, channel=(0, 1, 2)):
  pos, depth = result

  depth = 80 + (80 * (1 - depth)).round().astype(np.uint8)  # nice color range

  image[pos[:, 1], pos[:, 0], 0] = depth if 0 in channel else 0
  image[pos[:, 1], pos[:, 0], 1] = depth if 1 in channel else 0
  image[pos[:, 1], pos[:, 0], 2] = depth if 2 in channel else 0


def draw(image, landmarks):
  # let's calculate the portion of the image that contains the face
  x1, x2, y1, y2 = (
    np.min(landmarks[:, 0]),
    np.max(landmarks[:, 0]),
    np.min(landmarks[:, 1]),
    np.max(landmarks[:, 1])
  )
  # margin for glasses
  x1, x2, y1, y2 = (
    int(x1 - x1),
    int(x2 + x2 * 0.2),
    int(y1 - y1 * 0.5),
    int(y2 + y2 * 1.1)
  )
  x1 = max(0, x1)
  y1 = max(0, y1)
  x2 = min(x2, image.shape[1])
  y2 = min(y2, image.shape[0])

  # now we align the 3D models to the landmarks
  glass.transform(*get_transform(landmarks))

  if True: # draw face mesh
    glass.disable()
    draw_mesh(
      image,
      embree.run(head, x1, y1, x2, y2),
      channel=(0, 1, 2)
    )
    glass.enable()
  if False:  # draw glass mesh
    head.disable()
    draw_mesh(
      image,
      embree.run(glass, x1, y1, x2, y2),
      channel=(0,)
    )
    head.enable()
  if True:  # draw occluded glass
    draw_mesh(
      image,
      embree.run(glass, x1, y1, x2, y2),
      channel=(1, 2)
    )

  return image
