from time import perf_counter


def performance():
  value, n = 0, 0

  def start():
    nonlocal value, n
    st = perf_counter()

    def end():
      nonlocal value, n, st
      value += perf_counter() - st
      n += 1
      print(f'Performance: {value / n:.4f}s')

    return end

  return start


from numpy import cos, sin, array, matmul


def transform(vertices, scale, translate, rotate):
  tx, ty, tz    = translate
  crx, cry, crz = cos(rotate)
  srx, sry, srz = sin(rotate)

  T = array([
    [scale , 0     , 0     , tx] ,
    [0     , scale , 0     , ty] ,
    [0     , 0     , scale , tz] ,
    [0     , 0     , 0     , 1]
  ])
  Rx = array([
    [1 , 0   , 0    , 0] ,
    [0 , crx , -srx , 0] ,
    [0 , srx , crx  , 0] ,
    [0 , 0   , 0    , 1] ,
  ])
  Ry = array([
    [cry  , 0 , sry , 0] ,
    [0    , 1 , 0   , 0] ,
    [-sry , 0 , cry , 0] ,
    [0    , 0 , 0   , 1] ,
  ])
  Rz = array([
    [crz , -srz , 0 , 0] ,
    [srz , crz  , 0 , 0] ,
    [0   , 0    , 1 , 0] ,
    [0   , 0    , 0 , 1] ,
  ])

  matrix = matmul(matmul(matmul(T, Rx), Ry), Rz)
  for i, row in enumerate(vertices):
    vx, vy, vz = vertices[i]
    res = matmul(matrix, array([vx, vy, vz, 1]))
    vertices[i] = (res[0], res[1], res[2])
