from numpy import float32, uint32
from trimesh import load

from embree.api import init, release, run, commitScene, \
  initGeometry, disableGeometry, enableGeometry, commitGeometry, transformGeometry, removeGeometry


class Mesh(object):
  def __init__(self, name, embree):
    trimesh = load(name)
    self.vertices = trimesh.vertices.astype(float32)
    self.indices = trimesh.faces.astype(uint32)
    self.vbase = self.vertices.copy()

    self.geoID = embree.addGeometry(self)

  def disable(self):
    disableGeometry(self.geoID)

  def enable(self):
    enableGeometry(self.geoID)

  def transform(self, scale, translate, rotate):
    transformGeometry(self.vbase, self.vertices, scale, translate, rotate)


class Embree(object):
  def __init__(self):
    if (error := init()) != 0:
      print('Oh, no!', error)
      exit(error)
    self.geometries = set()

  def addGeometry(self, mesh):
    geoID = initGeometry(mesh.vertices, mesh.indices)
    self.geometries.add(geoID)
    return geoID

  def rmGeometry(self, mesh):
    removeGeometry(mesh.geoID)
    self.geometries.remove(mesh.geoID)

  def run(self, mesh, minX, minY, maxX, maxY):
    for geoID in self.geometries:
      commitGeometry(geoID)
    return run(minX, minY, maxX, maxY, mesh.geoID)

  def __del__(self):
    release()
