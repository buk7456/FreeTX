#include "Arduino.h"

#include "mathHelpers.h"

int32_t calcTangent(int16_t xValues[], int16_t yValues[], uint8_t numValues, uint8_t i);

//--------------------------------------------------------------------------------------------------

int32_t divRoundClosest(int32_t n, int32_t d)
{
  if(d == 0)
    return 0;
  else
    return ((n < 0) ^ (d < 0)) ? ((n - d/2)/d) : ((n + d/2)/d);
}

//--------------------------------------------------------------------------------------------------

// Implementation of linear Interpolation using integers.
// The x values must be ordered in ascending.
// Formula used is y = y0 + ((x - x0)*(y1 - y0))/(x1 - x0).
// For infinite slope we simply return the immediate left y value if x is in the first half
// or the immediate right y value if x is in the second half.
// The implementation works well enough for our range of -500 to 500 without internally overflowing.

int16_t linearInterpolate(int16_t xValues[], int16_t yValues[], uint8_t numValues, int16_t xVal)
{
  int32_t y = 0;
  if(xVal < xValues[0]) 
    y = yValues[0]; 
  else if(xVal > xValues[numValues - 1])
    y = yValues[numValues - 1];
  else  //is in range, interpolate
  { 
    int16_t xMid = (xValues[0] + xValues[numValues - 1]) / 2;
    
    for(uint8_t i = 0; i < numValues - 1; i++)
    {
      if(xVal >= xValues[i] && xVal <= xValues[i + 1])
      {
        int32_t x0 = xValues[i];
        int32_t x1 = xValues[i + 1];
        int32_t y0 = yValues[i];
        int32_t y1 = yValues[i + 1];
        int32_t x = xVal;
        if(x0 == x1) //infinite slope
        {
          if(x <= xMid) 
            y = y0;
          else 
            y = y1;
        }
        else //interpolate
          y = (((x - x0) * (y1 - y0)) + (y0 * (x1 - x0))) / (x1 - x0);
        
        if(x <= xMid)
          break; 
      }
    }
  }
  return (int16_t) y; 
}

//--------------------------------------------------------------------------------------------------

// Implementation of hermite cubic spline interpolation.
// The x values must be ordered in ascending.
// See the following Wikipedia articles for the functions used.
// https://en.wikipedia.org/wiki/Cubic_Hermite_spline
// https://en.wikipedia.org/wiki/Monotone_cubic_interpolation
// For our implementation as we are using integer math, we need to use some multiplier to scale
// up the math to avoid losing precision. A multiplier of say 1000 is sufficient for our application.
// We then scale back the result after calculations.
// For infinite slope we simply return the immediate left y value if x is in the first half
// or the immediate right y value if x is in the second half.
// The implementation works well enough for our range of -500 to 500 without internally overflowing.

int16_t cubicHermiteInterpolate(int16_t xValues[], int16_t yValues[], uint8_t numValues, int16_t xVal)
{
  int32_t y = 0;
  if(xVal < xValues[0]) 
    y = yValues[0]; 
  else if(xVal > xValues[numValues - 1])
    y = yValues[numValues - 1];
  else  //is in range, interpolate
  {
    int16_t xMid = (xValues[0] + xValues[numValues - 1]) / 2;
    
    for(uint8_t i = 0; i < numValues - 1; i++)
    {
      if(xVal >= xValues[i] && xVal <= xValues[i + 1])
      {
        int16_t x0 = xValues[i];
        int16_t x1 = xValues[i + 1];
        int16_t y0 = yValues[i];
        int16_t y1 = yValues[i + 1];
        int16_t x = xVal;
        
        if(x1 == x0) //infinite slope
        {
          if(x <= xMid) 
            y = y0;
          else 
            y = y1;
        }
        else //interpolate
        {
          const int32_t multiplier = 1024; 
        
          int32_t dx = x1 - x0;
          int32_t t = (multiplier * (x - x0)) / dx;
          int32_t tpow2 = (t * t) / multiplier;
          int32_t tpow3 = (tpow2 * t) / multiplier;
          
          //hermite basis functions
          int32_t h00 = 2*tpow3 - 3*tpow2 + multiplier;
          int32_t h10 = tpow3 - 2*tpow2 + t;
          int32_t h01 = -2*tpow3 + 3*tpow2;
          int32_t h11 = tpow3 - tpow2;
          
          //tangents
          int32_t m0 = calcTangent(xValues, yValues, numValues, i);
          int32_t m1 = calcTangent(xValues, yValues, numValues, i + 1);
          
          //calculate y
          y = h00*y0 + ((h10*m0)/multiplier)*dx + h01*y1 + ((h11*m1)/multiplier)*dx;
          y /= multiplier;
        }
        
        if(x <= xMid)
          break; 
      }
    }
  }
  return (int16_t) y;
}

int32_t calcTangent(int16_t xValues[], int16_t yValues[], uint8_t numValues, uint8_t i)
{
  const int32_t multiplier = 1024;
  
  // Compute the slopes of the secant lines between successive points. 
  // For the endpoints, use one-sided differences.
  
  int32_t m = 0;
  if(i == 0) //endpoint
  {
    int16_t x0 = xValues[0];
    int16_t x1 = xValues[1];
    int16_t y0 = yValues[0];
    int16_t y1 = yValues[1];
    m = (multiplier * (y1 - y0)) / ((x1 != x0) ? (x1 - x0) : 1);
  }
  else if(i == numValues - 1) //endpoint
  {
    int16_t x0 = xValues[numValues - 2];
    int16_t x1 = xValues[numValues - 1];
    int16_t y0 = yValues[numValues - 2];
    int16_t y1 = yValues[numValues - 1];
    m = (multiplier * (y1 - y0)) / ((x1 != x0) ? (x1 - x0) : 1);
  }
  else //interior points
  {
    int16_t x0 = xValues[i - 1];
    int16_t x1 = xValues[i];
    int16_t x2 = xValues[i + 1];
    int16_t y0 = yValues[i - 1];
    int16_t y1 = yValues[i];
    int16_t y2 = yValues[i + 1];
    
    //calculate slopes of secant lines
    int32_t d0 = (multiplier * (y1 - y0)) / ((x1 != x0) ? (x1 - x0) : 1);
    int32_t d1 = (multiplier * (y2 - y1)) / ((x2 != x1) ? (x2 - x1) : 1);

    //initialise tangent as the average of the secants
    m = (d0 + d1) / 2;
    
    //apply rules for monotonicity
    if(d0 == 0 || d1 == 0 || (d0 > 0 && d1 < 0) || (d0 < 0 && d1 > 0))
      m = 0;
    else
    {
      /* 
      int32_t a = multiplier * m / d0;
      int32_t b = multiplier * m / d1;
      if(a > (multiplier * 3))
        m = 3 * d0;
      else if(b > (multiplier * 3))
        m = 3 * d1;  
      */
      //slightly faster implementation 
      int32_t p = d0 * 3;
      int32_t q = d1 * 3;
      if((p > 0 && m > p) || (p < 0 && m < p)) 
        m = p;
      else if((q > 0 && m > q) || (q < 0 && m < q))
        m = q;
    }
  }
  return m;
}

//--------------------------------------------------------------------------------------------------

/**
 * Returns the distance in metres along the surface of earth, between two points specified as 
 * signed decimal degrees (latitude and longitude).
 *
 * Method:
 *   Uses the Great-circle distance, treats Earth as a sphere of radius 6,371,000 m and 
 *   computes the central angle with the numerically stable atan2 form of the spherical Vincenty formula. 
 *   Unlike the plain law of cosines, it stays accurate for very short distances and for nearly antipodal points.
 *
 * Accuracy:
 *   Model error is up to about 0.5% because Earth is an oblate spheroid, not a sphere. 
 *   For survey-grade results use an ellipsoidal method instead.
 *
 * Limitations:
 *   - No input validation: out-of-range latitudes or NaN inputs give meaningless results.
 *   - On boards where a double is 32-bit (e.g. AVR Arduinos), floating-point rounding can 
 *     dominate over short distances (tens of meters).
 *
 * See the following Wikipedia article for reference.
 * https://en.wikipedia.org/wiki/Great-circle_distance
 */

double distanceBetween(double lat1, double long1, double lat2, double long2)
{
  const double EARTH_RADIUS_METRES = 6371000.0;

  double phi1 = radians(lat1);
  double phi2 = radians(lat2);
  double dLon = radians(long1 - long2);

  double sinDLon = sin(dLon);
  double cosDLon = cos(dLon);
  double sinPhi1 = sin(phi1);
  double cosPhi1 = cos(phi1);
  double sinPhi2 = sin(phi2);
  double cosPhi2 = cos(phi2);

  double y = sqrt(sq((cosPhi1 * sinPhi2) - (sinPhi1 * cosPhi2 * cosDLon)) + sq(cosPhi2 * sinDLon));
  double x = (sinPhi1 * sinPhi2) + (cosPhi1 * cosPhi2 * cosDLon);

  return atan2(y, x) * EARTH_RADIUS_METRES;
}
