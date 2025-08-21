//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define EARTH_RADIUS 6371.01
#define TO_RADIANS 0.0174532925
#define TO_DEGREES 57.29577951

typedef struct {
  double lat;
  double lon;
} Coordinate;

double distance(Coordinate c1, Coordinate c2)
{
  double lat1 = c1.lat * TO_RADIANS;
  double lon1 = c1.lon * TO_RADIANS;
  double lat2 = c2.lat * TO_RADIANS;
  double lon2 = c2.lon * TO_RADIANS;

  double dlon = lon2 - lon1;
  double dlat = lat2 - lat1;

  double a = pow(sin(dlat / 2), 2) + cos(lat1) * cos(lat2) * pow(sin(dlon / 2), 2);
  double c = 2 * atan2(sqrt(a), sqrt(1 - a));

  return EARTH_RADIUS * c;
}

double bearing(Coordinate c1, Coordinate c2)
{
  double lat1 = c1.lat * TO_RADIANS;
  double lon1 = c1.lon * TO_RADIANS;
  double lat2 = c2.lat * TO_RADIANS;
  double lon2 = c2.lon * TO_RADIANS;

  double y = sin(lon2 - lon1) * cos(lat2);
  double x = cos(lat1) * sin(lat2) - sin(lat1) * cos(lat2) * cos(lon2 - lon1);

  return atan2(y, x) * TO_DEGREES;
}

int main()
{
  Coordinate current_pos = {48.8582, 2.2945};
  Coordinate dest_pos = {48.8629, 2.3457};

  double dist = distance(current_pos, dest_pos);
  double bear = bearing(current_pos, dest_pos);

  printf("Distance: %.2f km\n", dist);
  printf("Bearing: %.2f degrees\n", bear);

  return 0;
}