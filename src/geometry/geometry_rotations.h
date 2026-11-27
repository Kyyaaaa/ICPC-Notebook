const double PI = acos(-1.0);
const double EPS = 1e-9;

struct Vec2 {
  double x, y;
};

// Floating-point utilities
bool isZero(double x) {
  return fabs(x) < EPS;
}

double cleanZero(double x) {
  return isZero(x) ? 0.0 : x;
}

Vec2 cleanVec(Vec2 v) {
  return {cleanZero(v.x), cleanZero(v.y)};
}

// Normalize an angle to [0, 360)
double normalizeAngle(double deg) {
  deg = fmod(deg, 360.0);
  if (deg < 0) deg += 360.0;
  return deg;
}

// Convert between degrees and radians
double toRad(double deg) {
  return deg * PI / 180.0;
}

double toDeg(double rad) {
  return rad * 180.0 / PI;
}

// Basic vector operations
Vec2 addVec(Vec2 a, Vec2 b) {
  return cleanVec({a.x + b.x, a.y + b.y});
}

Vec2 subVec(Vec2 a, Vec2 b) {
  return cleanVec({a.x - b.x, a.y - b.y});
}

bool isEqual(Vec2 a, Vec2 b) {
  return isZero(a.x - b.x) && isZero(a.y - b.y);
}

// Rotate by exactly 90 degrees without trigonometry
Vec2 rotateLeft90(Vec2 v) {
  return cleanVec({-v.y, v.x});
}

Vec2 rotateRight90(Vec2 v) {
  return cleanVec({v.y, -v.x});
}

// Rotate counterclockwise by radians
Vec2 rotateLeftRad(Vec2 v, double rad) {
  double c = cos(rad), s = sin(rad);
  return cleanVec({
    v.x * c - v.y * s,
    v.x * s + v.y * c
  });
}

// Rotate clockwise by radians
Vec2 rotateRightRad(Vec2 v, double rad) {
  return rotateLeftRad(v, -rad);
}

// Rotate counterclockwise by degrees
// Handle multiples of 90 degrees without trigonometry
Vec2 rotateLeft(Vec2 v, double deg) {
  double d = normalizeAngle(deg);

  if (isZero(d) || isZero(d - 360)) return cleanVec(v);
  if (isZero(d - 90))  return rotateLeft90(v);
  if (isZero(d - 180)) return cleanVec({-v.x, -v.y});
  if (isZero(d - 270)) return rotateRight90(v);

  return rotateLeftRad(v, toRad(d));
}

// Rotate clockwise by degrees
Vec2 rotateRight(Vec2 v, double deg) {
  return rotateLeft(v, -deg);
}

// Rotate point p around center counterclockwise by degrees
Vec2 rotateAround(Vec2 p, Vec2 center, double deg) {
  return addVec(rotateLeft(subVec(p, center), deg), center);
}

// Construct a vector from its direction and length
// Prefer this over repeated rotations to reduce accumulated errors
Vec2 vecFromAngle(double deg, double len = 1.0) {
  return rotateLeft({len, 0.0}, deg);
}