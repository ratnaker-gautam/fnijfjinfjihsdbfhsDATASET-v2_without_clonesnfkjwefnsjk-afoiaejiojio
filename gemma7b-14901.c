//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a structure to represent a haunted house
typedef struct HauntedHouse {
  char name[20];
  int rooms;
  struct HauntedHouse* next;
} HauntedHouse;

// Create a linked list of haunted houses
HauntedHouse* head = NULL;

// Function to add a haunted house to the list
void addHauntedHouse(char* name, int rooms) {
  HauntedHouse* newHouse = (HauntedHouse*)malloc(sizeof(HauntedHouse));
  strcpy(newHouse->name, name);
  newHouse->rooms = rooms;
  newHouse->next = NULL;

  if (head == NULL) {
    head = newHouse;
  } else {
    HauntedHouse* currentHouse = head;
    while (currentHouse->next != NULL) {
      currentHouse = currentHouse->next;
    }
    currentHouse->next = newHouse;
  }
}

// Function to simulate a haunted house
void simulateHauntedHouse() {
  HauntedHouse* currentHouse = head;
  while (currentHouse) {
    printf("You are in the %s.\n", currentHouse->name);
    printf("There are %d rooms in this house.\n", currentHouse->rooms);
    printf("Do you want to explore the house? (Y/N) ");

    char answer;
    scanf("%c", &answer);

    switch (answer) {
      case 'Y':
        exploreHauntedHouse(currentHouse);
        break;
      case 'N':
        break;
      default:
        printf("Invalid input.\n");
        break;
    }
    currentHouse = currentHouse->next;
  }
}

// Function to explore a haunted house
void exploreHauntedHouse(HauntedHouse* currentHouse) {
  printf("You have entered the %s.\n", currentHouse->name);
  printf("The rooms in this house are:\n");

  for (int i = 0; i < currentHouse->rooms; i++) {
    printf("%d. %s\n", i + 1, currentHouse->name);
  }

  printf("Do you want to explore further? (Y/N) ");

  char answer;
  scanf("%c", &answer);

  switch (answer) {
    case 'Y':
      simulateHauntedHouse();
      break;
    case 'N':
      break;
    default:
      printf("Invalid input.\n");
      break;
  }
}

int main() {
  // Add some haunted houses to the list
  addHauntedHouse("The Thorn Mansion", 10);
  addHauntedHouse("The Blackwood Manor", 12);
  addHauntedHouse("The Hill House", 8);

  // Simulate the haunted house
  simulateHauntedHouse();

  return 0;
}