//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_ITEMS 10

typedef struct {
  char* name;
  char* description;
  int north;
  int south;
  int east;
  int west;
  int item;
} Room;

typedef struct {
  char* name;
  char* description;
} Item;

Room rooms[MAX_ROOMS];
Item items[MAX_ITEMS];
int numRooms = 0;
int numItems = 0;
int currentRoom = 0;
int inventory[MAX_ITEMS];

void addRoom(char* name, char* description, int north, int south, int east, int west, int item) {
  rooms[numRooms].name = strdup(name);
  rooms[numRooms].description = strdup(description);
  rooms[numRooms].north = north;
  rooms[numRooms].south = south;
  rooms[numRooms].east = east;
  rooms[numRooms].west = west;
  rooms[numRooms].item = item;
  numRooms++;
}

void addItem(char* name, char* description) {
  items[numItems].name = strdup(name);
  items[numItems].description = strdup(description);
  numItems++;
}

void printRoom() {
  printf("%s\n", rooms[currentRoom].name);
  printf("%s\n", rooms[currentRoom].description);
  printf("Exits:\n");
  if (rooms[currentRoom].north != -1) printf("  North: %s\n", rooms[rooms[currentRoom].north].name);
  if (rooms[currentRoom].south != -1) printf("  South: %s\n", rooms[rooms[currentRoom].south].name);
  if (rooms[currentRoom].east != -1) printf("  East: %s\n", rooms[rooms[currentRoom].east].name);
  if (rooms[currentRoom].west != -1) printf("  West: %s\n", rooms[rooms[currentRoom].west].name);
  if (rooms[currentRoom].item != -1) printf("Item: %s\n", items[rooms[currentRoom].item].name);
}

void processInput(char* input) {
  if (strcmp(input, "north") == 0) {
    if (rooms[currentRoom].north != -1) {
      currentRoom = rooms[currentRoom].north;
      printRoom();
    } else {
      printf("There is no exit to the north.\n");
    }
  } else if (strcmp(input, "south") == 0) {
    if (rooms[currentRoom].south != -1) {
      currentRoom = rooms[currentRoom].south;
      printRoom();
    } else {
      printf("There is no exit to the south.\n");
    }
  } else if (strcmp(input, "east") == 0) {
    if (rooms[currentRoom].east != -1) {
      currentRoom = rooms[currentRoom].east;
      printRoom();
    } else {
      printf("There is no exit to the east.\n");
    }
  } else if (strcmp(input, "west") == 0) {
    if (rooms[currentRoom].west != -1) {
      currentRoom = rooms[currentRoom].west;
      printRoom();
    } else {
      printf("There is no exit to the west.\n");
    }
  } else if (strcmp(input, "take") == 0) {
    if (rooms[currentRoom].item != -1) {
      inventory[rooms[currentRoom].item] = 1;
      printf("You took the %s.\n", items[rooms[currentRoom].item].name);
      rooms[currentRoom].item = -1;
    } else {
      printf("There is nothing to take.\n");
    }
  } else if (strcmp(input, "inventory") == 0) {
    printf("Inventory:\n");
    for (int i = 0; i < numItems; i++) {
      if (inventory[i]) {
        printf("  %s\n", items[i].name);
      }
    }
  } else if (strcmp(input, "quit") == 0) {
    exit(0);
  } else {
    printf("I don't understand that command.\n");
  }
}

int main() {
  // Create the rooms
  addRoom("Foyer", "You are in the foyer of a large house. A grand staircase leads up to the second floor.", -1, 1, 2, -1, -1);
  addRoom("Living Room", "You are in the living room. A large fireplace dominates one wall.", -1, -1, -1, 1, -1);
  addRoom("Dining Room", "You are in the dining room. A long table with chairs is set for a feast.", -1, -1, -1, 2, -1);
  addRoom("Kitchen", "You are in the kitchen. A large oven and stove take up most of the space.", -1, -1, -1, 3, -1);
  addRoom("Second Floor", "You are on the second floor of the house. There are several doors leading to different rooms.", 0, -1, 5, 4, -1);
  addRoom("Master Bedroom", "You are in the master bedroom. A large bed takes up most of the space.", -1, -1, -1, -1, -1);
  addRoom("Guest Bedroom", "You are in the guest bedroom. A twin bed and a dresser are the only furniture.", -1, -1, -1, -1, -1);
  addRoom("Bathroom", "You are in the bathroom. A toilet, sink, and bathtub are the only fixtures.", -1, -1, -1, -1, -1);
  addRoom("Study", "You are in the study. A large desk and bookcase take up most of the space.", -1, -1, -1, -1, -1);

  // Create the items
  addItem("Key", "A small, silver key.");
  addItem("Sword", "A sharp, steel sword.");
  addItem("Shield", "A large, wooden shield.");
  addItem("Potion", "A small, glass bottle filled with a red liquid.");

  // Start the game
  printRoom();
  while (1) {
    char input[256];
    printf("> ");
    scanf("%s", input);
    processInput(input);
  }

  return 0;
}