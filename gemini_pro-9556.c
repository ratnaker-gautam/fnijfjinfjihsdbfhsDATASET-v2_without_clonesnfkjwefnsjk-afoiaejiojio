//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

// Define the global variables
int food, water, ammo, fuel, medical, tools;
int days_survived;

// Define the function prototypes
void init_supplies();
void print_supplies();
void scavenge_for_supplies();
void use_supplies();
void check_for_death();

// Init the supplies
void init_supplies() {
  food = 10;
  water = 10;
  ammo = 10;
  fuel = 10;
  medical = 10;
  tools = 10;
  days_survived = 0;
}

// Print the supplies
void print_supplies() {
  printf("=================================================================\n");
  printf("Day %d\n", days_survived);
  printf("Food: %d\n", food);
  printf("Water: %d\n", water);
  printf("Ammo: %d\n", ammo);
  printf("Fuel: %d\n", fuel);
  printf("Medical: %d\n", medical);
  printf("Tools: %d\n", tools);
  printf("=================================================================\n");
}

// Scavenge for supplies
void scavenge_for_supplies() {
  // Randomly generate the amount of supplies found
  int found_food = rand() % 5;
  int found_water = rand() % 5;
  int found_ammo = rand() % 5;
  int found_fuel = rand() % 5;
  int found_medical = rand() % 5;
  int found_tools = rand() % 5;

  // Add the found supplies to the current supplies
  food += found_food;
  water += found_water;
  ammo += found_ammo;
  fuel += found_fuel;
  medical += found_medical;
  tools += found_tools;
}

// Use supplies
void use_supplies() {
  // Randomly generate the amount of supplies used
  int used_food = rand() % 2;
  int used_water = rand() % 2;
  int used_ammo = rand() % 2;
  int used_fuel = rand() % 2;
  int used_medical = rand() % 2;
  int used_tools = rand() % 2;

  // Subtract the used supplies from the current supplies
  food -= used_food;
  water -= used_water;
  ammo -= used_ammo;
  fuel -= used_fuel;
  medical -= used_medical;
  tools -= used_tools;
}

// Check for death
void check_for_death() {
  // If any of the supplies are 0, the player is dead
  if (food == 0 || water == 0 || ammo == 0 || fuel == 0 || medical == 0 || tools == 0) {
    printf("You have died.\n");
    exit(0);
  }
}

// Main function
int main() {
  // Init the supplies
  init_supplies();

  // Loop until the player dies
  while (1) {
    // Print the supplies
    print_supplies();

    // Scavenge for supplies
    scavenge_for_supplies();

    // Use supplies
    use_supplies();

    // Check for death
    check_for_death();

    // Increment the days survived
    days_survived++;
  }

  return 0;
}