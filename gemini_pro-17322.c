//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ALIEN_SPECIES 100
#define MAX_ALIEN_INVASIONS 100
#define MAX_ALIEN_INVASION_DURATION 100

typedef struct {
  char *name;
  int population;
  int technology_level;
  int aggression_level;
} alien_species;

typedef struct {
  alien_species *invading_species;
  int start_date;
  int end_date;
} alien_invasion;

int main(void) {
  // Seed the random number generator
  srand(time(NULL));

  // Create an array of alien species
  alien_species alien_species_array[MAX_ALIEN_SPECIES];
  for (int i = 0; i < MAX_ALIEN_SPECIES; i++) {
    alien_species_array[i].name = malloc(32);
    sprintf(alien_species_array[i].name, "Alien Species %d", i);
    alien_species_array[i].population = rand() % 1000000000;
    alien_species_array[i].technology_level = rand() % 10;
    alien_species_array[i].aggression_level = rand() % 10;
  }

  // Create an array of alien invasions
  alien_invasion alien_invasion_array[MAX_ALIEN_INVASIONS];
  for (int i = 0; i < MAX_ALIEN_INVASIONS; i++) {
    alien_invasion_array[i].invading_species = &alien_species_array[rand() % MAX_ALIEN_SPECIES];
    alien_invasion_array[i].start_date = rand() % 1000;
    alien_invasion_array[i].end_date = alien_invasion_array[i].start_date + rand() % MAX_ALIEN_INVASION_DURATION;
  }

  // Calculate the probability of an alien invasion
  double probability_of_alien_invasion = 0.0;
  for (int i = 0; i < MAX_ALIEN_INVASIONS; i++) {
    probability_of_alien_invasion += alien_invasion_array[i].invading_species->aggression_level * alien_invasion_array[i].invading_species->technology_level / 100.0;
  }

  // Print the probability of an alien invasion
  printf("The probability of an alien invasion is: %.2f%%\n", probability_of_alien_invasion * 100.0);

  // Free the memory allocated for the alien species and alien invasions
  for (int i = 0; i < MAX_ALIEN_SPECIES; i++) {
    free(alien_species_array[i].name);
  }

  return 0;
}