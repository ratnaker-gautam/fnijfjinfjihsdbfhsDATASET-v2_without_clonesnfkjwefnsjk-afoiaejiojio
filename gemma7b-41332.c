//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: recursive
#include <stdio.h>
#include <math.h>

void solar_system(int planet_num, double distance, double speed)
{
  switch (planet_num)
  {
    case 1:
      printf("Planet: Sun\n");
      break;
    case 2:
      printf("Planet: Mercury\n");
      break;
    case 3:
      printf("Planet: Venus\n");
      break;
    case 4:
      printf("Planet: Earth\n");
      break;
    case 5:
      printf("Planet: Mars\n");
      break;
    case 6:
      printf("Planet: Jupiter\n");
      break;
    case 7:
      printf("Planet: Saturn\n");
      break;
    case 8:
      printf("Planet: Uranus\n");
      break;
    case 9:
      printf("Planet: Neptune\n");
      break;
    default:
      printf("Invalid planet number\n");
      break;
  }

  double orbital_period = 365.25 * distance / speed;
  printf("Distance: %.2f AU\n", distance);
  printf("Speed: %.2f km/s\n", speed);
  printf("Orbital Period: %.2f years\n", orbital_period);

  if (planet_num < 9)
  {
    solar_system(planet_num + 1, distance * 2, speed * 0.8);
  }
}

int main()
{
  solar_system(2, 0.39, 48);
  return 0;
}