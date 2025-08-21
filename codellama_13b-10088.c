//Code Llama-13B DATASET v1.0 Category: Haunted House Simulator ; Style: energetic
// Haunted House Simulator
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_OBSTACLES 10
#define MAX_PATH 20
#define MAX_NAME 20
#define MAX_HAUNTED_HOUSES 10

// Struct for obstacles
typedef struct {
  char name[MAX_NAME];
  char description[MAX_PATH];
} obstacle_t;

// Struct for haunted houses
typedef struct {
  char name[MAX_NAME];
  char description[MAX_PATH];
  obstacle_t obstacles[MAX_OBSTACLES];
} haunted_house_t;

// Array of haunted houses
haunted_house_t haunted_houses[MAX_HAUNTED_HOUSES] = {
  {
    "Crazy Castle",
    "A castle with a history of hauntings and a labyrinthine structure.",
    {
      { "Spiked walls", "The walls are covered in sharp spikes, making it difficult to navigate." },
      { "Ghostly apparitions", "You see ghostly apparitions darting around the castle." },
      { "Creepy creatures", "You hear strange noises and see shadowy figures lurking in the corners." },
    },
  },
  {
    "The Cursed Forest",
    "A dense forest with a dark history of witchcraft and supernatural occurrences.",
    {
      { "Twisted trees", "The trees are twisted and gnarled, making it difficult to navigate." },
      { "Bewitched creatures", "You see strange creatures that seem to be under a curse." },
      { "Eerie whispers", "You hear eerie whispers in the wind." },
    },
  },
  {
    "The Haunted Mansion",
    "A grand mansion with a dark history of murder and mayhem.",
    {
      { "Ghostly apparitions", "You see ghostly apparitions lurking in the halls." },
      { "Cold spots", "You feel a chill in the air, even in the hottest summer days." },
      { "Broken doors", "You see doors that seem to be stuck open, even when you close them." },
    },
  },
};

// Function to get a random haunted house
haunted_house_t get_random_haunted_house() {
  int idx = rand() % MAX_HAUNTED_HOUSES;
  return haunted_houses[idx];
}

// Function to get a random obstacle
obstacle_t get_random_obstacle(haunted_house_t *house) {
  int idx = rand() % MAX_OBSTACLES;
  return house->obstacles[idx];
}

// Function to generate a haunted house adventure
void generate_haunted_house_adventure() {
  haunted_house_t house = get_random_haunted_house();
  printf("You find yourself in the eerie %s.\n", house.name);
  printf("The description is: %s\n", house.description);
  printf("You see the following obstacles:\n");
  for (int i = 0; i < MAX_OBSTACLES; i++) {
    obstacle_t obstacle = get_random_obstacle(&house);
    printf("  %s: %s\n", obstacle.name, obstacle.description);
  }
  printf("You must navigate through the haunted house and overcome the obstacles to survive.\n");
  printf("What do you do?\n");
}

int main() {
  srand(time(NULL));
  generate_haunted_house_adventure();
  return 0;
}