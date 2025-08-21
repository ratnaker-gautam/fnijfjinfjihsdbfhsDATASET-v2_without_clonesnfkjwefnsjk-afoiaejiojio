//Gemma-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void cosmic_soup_blender(int galactic_soup_consistency, int meteor_impact_severity) {
  int alien_invasion_probability = 0;
  switch (galactic_soup_consistency) {
    case 0:
      alien_invasion_probability = 0;
      break;
    case 1:
      alien_invasion_probability = 1;
      break;
    case 2:
      alien_invasion_probability = 5;
      break;
    case 3:
      alien_invasion_probability = 10;
      break;
    case 4:
      alien_invasion_probability = 15;
      break;
    case 5:
      alien_invasion_probability = 20;
      break;
  }

  switch (meteor_impact_severity) {
    case 0:
      alien_invasion_probability = alien_invasion_probability / 2;
      break;
    case 1:
      alien_invasion_probability = alien_invasion_probability * 2;
      break;
    case 2:
      alien_invasion_probability = alien_invasion_probability * 3;
      break;
    case 3:
      alien_invasion_probability = alien_invasion_probability * 4;
      break;
    case 4:
      alien_invasion_probability = alien_invasion_probability * 5;
      break;
    case 5:
      alien_invasion_probability = alien_invasion_probability * 6;
      break;
  }

  printf("Alien invasion probability: %d%%\n", alien_invasion_probability);
}

int main() {
  cosmic_soup_blender(2, 1);
  return 0;
}