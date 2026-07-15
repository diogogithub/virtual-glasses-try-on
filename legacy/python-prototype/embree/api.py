from ctypes import CDLL, c_uint, c_int, c_float
from ctypes import POINTER as P, Structure
from os import path

import numpy as np

lib = CDLL(path.join(path.dirname(path.realpath(__file__)), 'libray.so'))


class Array(Structure):
  _fields_ = [
    ('size', c_uint),
    ('pos', P(c_uint)),
    ('dis', P(c_float)),
  ]


lib.init.restype = c_int
lib.initGeometry.argtypes = [P(c_float), P(c_uint), c_uint, c_uint]
lib.initGeometry.restype  = c_uint
lib.transformGeometry.argtypes = [P(c_float), P(c_float), c_uint, c_float, c_float, c_float, c_float, c_float, c_float, c_float]
lib.disableGeometry.argtypes = [c_uint]
lib.enableGeometry.argtypes = [c_uint]
lib.removeGeometry.argtypes = [c_uint]
lib.commitGeometry.argtypes = [c_uint]
lib.run.argtypes = [c_uint, c_uint, c_uint, c_uint, c_uint]
lib.run.restype = Array


def init():
  return lib.init()


def initGeometry(vertices, indices):
  nv, ni = vertices.shape[0], indices.shape[0]
  vertices = vertices.ctypes.data_as(P(c_float))
  indices  = indices.ctypes.data_as(P(c_uint))
  return lib.initGeometry(vertices, indices, nv, ni)


def transformGeometry(base, target, scale, translate, rotate):
  return lib.transformGeometry(
    base.ctypes.data_as(P(c_float)),
    target.ctypes.data_as(P(c_float)),
    target.shape[0],
    scale,
    rotate[0], rotate[1], rotate[2],
    translate[0], translate[1], translate[2]
  )


def disableGeometry(geoID):
  lib.disableGeometry(geoID)


def enableGeometry(geoID):
  lib.enableGeometry(geoID)


def removeGeometry(geoID):
  lib.removeGeometry(geoID)


def commitGeometry(geoID):
  lib.commitGeometry(geoID)


def commitScene():
  lib.commitScene()


def release():
  lib.release()


def run(minY, minX, maxY, maxX, geoID):
  result    = lib.run(minY, minX, maxY, maxX, geoID)
  positions = np.ctypeslib.as_array(result.pos, shape=(result.size, 2))
  distances = np.ctypeslib.as_array(result.dis, shape=(result.size,))
  return positions, distances
