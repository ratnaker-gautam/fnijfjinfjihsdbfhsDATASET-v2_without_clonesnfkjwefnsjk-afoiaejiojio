//Code Llama-13B DATASET v1.0 Category: Haunted House Simulator ; Style: brave
// Haunted House Simulator

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to store information about a haunted house
typedef struct {
  char name[50];
  int num_rooms;
  int num_ghosts;
  int num_obstacles;
  int num_treasures;
  int num_monsters;
  int num_items;
} House;

// Function to print the haunted house
void print_house(House house) {
  printf("Haunted House: %s\n", house.name);
  printf("Number of rooms: %d\n", house.num_rooms);
  printf("Number of ghosts: %d\n", house.num_ghosts);
  printf("Number of obstacles: %d\n", house.num_obstacles);
  printf("Number of treasures: %d\n", house.num_treasures);
  printf("Number of monsters: %d\n", house.num_monsters);
  printf("Number of items: %d\n", house.num_items);
}

// Function to create a random haunted house
House create_random_house() {
  House house;
  strcpy(house.name, "Haunted Mansion");
  house.num_rooms = rand() % 10 + 1;
  house.num_ghosts = rand() % 10 + 1;
  house.num_obstacles = rand() % 10 + 1;
  house.num_treasures = rand() % 10 + 1;
  house.num_monsters = rand() % 10 + 1;
  house.num_items = rand() % 10 + 1;
  return house;
}

// Function to simulate a haunted house
void simulate_house(House house) {
  printf("Simulating haunted house...\n");
  for (int i = 0; i < house.num_rooms; i++) {
    printf("Room %d: ", i);
    for (int j = 0; j < house.num_ghosts; j++) {
      printf("Ghost %d ", j);
    }
    for (int j = 0; j < house.num_obstacles; j++) {
      printf("Obstacle %d ", j);
    }
    for (int j = 0; j < house.num_treasures; j++) {
      printf("Treasure %d ", j);
    }
    for (int j = 0; j < house.num_monsters; j++) {
      printf("Monster %d ", j);
    }
    for (int j = 0; j < house.num_items; j++) {
      printf("Item %d ", j);
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));

  // Create a random haunted house
  House house = create_random_house();

  // Print the haunted house
  print_house(house);

  // Simulate the haunted house
  simulate_house(house);

  return 0;
}