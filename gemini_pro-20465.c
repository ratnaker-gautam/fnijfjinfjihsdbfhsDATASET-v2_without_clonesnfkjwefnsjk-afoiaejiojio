//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// A glimpse into the future of arithmetic, where numbers dance in ethereal spheres.

// Define the celestial realm of variables.
float ethereal_nadir, celestial_zenith, cosmic_mean;

// Summon the ethereal powers.
void ethereal_invocation() {
  // Invoke the primordial source of numbers, where infinity resides.
  srand(time(NULL));
  
  // Generate the ethereal nadir, a point of enigmatic darkness.
  ethereal_nadir = (float)rand() / RAND_MAX;
  
  // Ascend to the celestial zenith, a summit of radiant brilliance.
  celestial_zenith = 1.0f - ethereal_nadir;
  
  // Find the cosmic mean, where harmony prevails.
  cosmic_mean = (ethereal_nadir + celestial_zenith) / 2.0f;
}

// Embark on a cosmic journey.
int main() {
  // Invoke the ethereal powers, setting the stage for our arithmetic voyage.
  ethereal_invocation();
  
  // Begin our ascent, venturing into a labyrinth of calculations.
  printf("Our ethereal odyssey begins with the celestial zenith: %.2f\n", celestial_zenith);
  
  // Descend to the ethereal nadir, unraveling the mysteries of the unknown.
  printf("We delve into the ethereal nadir: %.2f\n", ethereal_nadir);
  
  // Ascend to the cosmic mean, seeking balance amidst the chaos.
  printf("Harmony guides us to the cosmic mean: %.2f\n", cosmic_mean);
  
  // Perform a celestial dance of additions, illuminating the void.
  printf("Addition weaves its magic: %.2f + %.2f = %.2f\n", ethereal_nadir, celestial_zenith, ethereal_nadir + celestial_zenith);
  
  // Embrace the elegance of subtractions, revealing hidden depths.
  printf("Subtraction unveils secrets: %.2f - %.2f = %.2f\n", celestial_zenith, ethereal_nadir, celestial_zenith - ethereal_nadir);
  
  // Multiply our knowledge, expanding the boundaries of understanding.
  printf("Multiplication magnifies: %.2f * %.2f = %.2f\n", ethereal_nadir, cosmic_mean, ethereal_nadir * cosmic_mean);
  
  // Divide our discoveries, seeking enlightenment in the ethereal realm.
  printf("Division illuminates: %.2f / %.2f = %.2f\n", celestial_zenith, cosmic_mean, celestial_zenith / cosmic_mean);
  
  // Ponder the mysteries of modular arithmetic, unlocking cryptic truths.
  printf("Modulus whispers secrets: %.2f %% %.2f = %.2f\n", ethereal_nadir, cosmic_mean, fmod(ethereal_nadir, cosmic_mean));
  
  // Ascend to the celestial heights, where the true nature of numbers emerges.
  printf("Our pilgrimage concludes with the celestial zenith: %.2f\n", celestial_zenith);
  
  // Return to the mortal realm, forever changed by our cosmic adventure.
  return 0;
}