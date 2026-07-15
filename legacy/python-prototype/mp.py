import mediapipe as mp
from cv2 import cvtColor, COLOR_BGR2RGB

from mesh import head

mp_drawing        = mp.solutions.drawing_utils
mp_drawing_styles = mp.solutions.drawing_styles
mp_face_mesh      = mp.solutions.face_mesh
drawing_spec      = mp_drawing.DrawingSpec(thickness=1, circle_radius=1)

# Setup face mesh detection
face_mesh = mp_face_mesh.FaceMesh(
  max_num_faces=1,
  refine_landmarks=True,
  min_detection_confidence=0.5,
  min_tracking_confidence=0.5
)


def get_landmarks(image):
  image.flags.writeable = False  # performance
  results = face_mesh.process(cvtColor(image, COLOR_BGR2RGB))
  image.flags.writeable = True  # performance

  if not results.multi_face_landmarks:
    return None

  nplm = head.vertices
  landmarks = results.multi_face_landmarks[0]
  for i in range(468):
    lm = landmarks.landmark[i]
    nplm[i, 0] = lm.x
    nplm[i, 1] = lm.y
    nplm[i, 2] = lm.z

  height, width = image.shape[:2]
  nplm[:, 0] *= width   # X
  nplm[:, 1] *= height  # Y
  nplm[:, 2] *= width   # Z
  return nplm
