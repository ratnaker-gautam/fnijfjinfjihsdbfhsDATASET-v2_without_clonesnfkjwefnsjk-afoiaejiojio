//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int main() {
  // Let's set the stage for our alien invasion probability calculator!

  // First, let's gather some information:

  // How many stars are there in the Milky Way galaxy?
  printf("How many stars are there in the Milky Way galaxy? (Enter a number): ");
  int num_stars;
  scanf("%d", &num_stars);

  // What is the average distance between stars in the Milky Way galaxy in light-years?
  printf("What is the average distance between stars in the Milky Way galaxy in light-years? (Enter a number): ");
  float avg_distance;
  scanf("%f", &avg_distance);

  // How fast can alien spaceships travel in light-years per year?
  printf("How fast can alien spaceships travel in light-years per year? (Enter a number): ");
  float alien_speed;
  scanf("%f", &alien_speed);

  // What is the probability that an alien spaceship will visit Earth in any given year?
  printf("What is the probability that an alien spaceship will visit Earth in any given year? (Enter a number between 0 and 1): ");
  float alien_visit_probability;
  scanf("%f", &alien_visit_probability);

  // Now let's calculate the probability of an alien invasion!

  // First, let's calculate the number of stars that alien spaceships can reach within a year:
  int reachable_stars = (int) (alien_speed / avg_distance);

  // Next, let's calculate the probability that an alien spaceship will visit any of these reachable stars in a given year:
  float reachable_stars_visit_probability = reachable_stars * alien_visit_probability;

  // Finally, let's calculate the probability of an alien invasion:
  float invasion_probability = pow(reachable_stars_visit_probability, num_stars);

  // Drumroll please... the moment you've been waiting for!

  // Let's display the probability of an alien invasion as a percentage:
  printf("\nProbability of an alien invasion: %.2f%%\n", invasion_probability * 100);

  // Now, let's get a little more creative!

  // Let's simulate a random alien invasion:

  // First, let's create a random number generator:
  srand(time(NULL));

  // Next, let's simulate the invasion:
  int invasion_occurred = (rand() % 100) < (invasion_probability * 100);

  // Finally, let's display the results:
  if (invasion_occurred) {
    printf("\n**BREAKING NEWS: ALIENS HAVE INVADED EARTH!**\n");
  } else {
    printf("\nWhew! It looks like we're safe from alien invaders... for now.\n");
  }

  return 0;
}