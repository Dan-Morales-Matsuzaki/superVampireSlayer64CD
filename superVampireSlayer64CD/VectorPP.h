#pragma once

class VectorPP 
{
public:
  float x = 0;
  float y = 0;

  VectorPP();
  VectorPP(float a_x, float a_y);

  bool operator==(const VectorPP & a_rVec) const;
  bool operator==(float a_fVal) const;
  bool operator!=(const VectorPP &a_rVec) const;
  bool operator>(const float rhs) const;

  VectorPP operator+(const VectorPP & a_rVec) const;
  VectorPP operator-(const VectorPP & a_rVec) const;
  VectorPP operator/(const float a_fVal) const;
  VectorPP operator*(const float a_fVal) const;

  void operator+=(const VectorPP & a_rVec);
  void operator-=(const VectorPP & a_rVec);
  void operator*=(const float a_fVal);
  void operator/=(const float a_fVal);

  float dist(const VectorPP & a_rVec) const;
};
