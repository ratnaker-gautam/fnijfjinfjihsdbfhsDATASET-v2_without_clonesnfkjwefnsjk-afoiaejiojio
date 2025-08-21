//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the haunted house
#define NUM_ROOMS 10
#define MAX_OBJECTS_PER_ROOM 5

struct room {
  char name[20];
  char description[80];
  struct object *objects[MAX_OBJECTS_PER_ROOM];
  int num_objects;
};

struct object {
  char name[20];
  char description[80];
  int is_scary;
};

// Create the haunted house
struct room rooms[NUM_ROOMS] = {
  {"Foyer", "You enter the foyer of the haunted house. It is dark and dusty, and there is a musty smell in the air.", NULL, 0},
  {"Living Room", "You enter the living room of the haunted house. The furniture is covered in dust sheets, and there is a large fireplace in the center of the room.", NULL, 0},
  {"Dining Room", "You enter the dining room of the haunted house. The table is set for a meal, but the food is long gone.", NULL, 0},
  {"Kitchen", "You enter the kitchen of the haunted house. The stove is cold, and the sink is full of dirty dishes.", NULL, 0},
  {"Master Bedroom", "You enter the master bedroom of the haunted house. The bed is unmade, and the closet door is open.", NULL, 0},
  {"Guest Bedroom", "You enter the guest bedroom of the haunted house. The bed is made, and there is a nightstand next to it.", NULL, 0},
  {"Bathroom", "You enter the bathroom of the haunted house. The toilet is clogged, and the sink is full of dirty water.", NULL, 0},
  {"Attic", "You enter the attic of the haunted house. It is dark and dusty, and there are boxes and furniture everywhere.", NULL, 0},
  {"Basement", "You enter the basement of the haunted house. It is dark and damp, and there is a strange noise coming from the far corner.", NULL, 0},
  {"Secret Room", "You enter the secret room of the haunted house. It is hidden behind a false wall, and it is filled with strange and wonderful objects.", NULL, 0}
};

// Create the objects in the haunted house
struct object objects[] = {
  {"Candelabra", "A large candelabra with five candles. The candles are unlit.", 0},
  {"Clock", "A grandfather clock. The clock is stopped at midnight.", 1},
  {"Doll", "A porcelain doll with a cracked face. The doll is missing an eye.", 1},
  {"Mirror", "A large mirror with a ornate frame. The mirror is cracked.", 1},
  {"Painting", "A painting of a woman in a white dress. The woman is smiling.", 0},
  {"Piano", "A grand piano. The piano is out of tune.", 0},
  {"Rug", "A Persian rug with a intricate design. The rug is faded and worn.", 0},
  {"Statue", "A marble statue of a man. The statue is missing an arm.", 1},
  {"Table", "A wooden table with four chairs. The table is set for a meal.", 0},
  {"Vase", "A crystal vase with a bouquet of flowers. The flowers are wilted.", 0}
};

// Function to generate a random number
int rand_int(int min, int max) {
  return rand() % (max - min + 1) + min;
}

// Function to place objects in rooms
void place_objects() {
  for (int i = 0; i < NUM_ROOMS; i++) {
    // Get the number of objects in the room
    int num_objects = rand_int(0, MAX_OBJECTS_PER_ROOM);

    // Place the objects in the room
    for (int j = 0; j < num_objects; j++) {
      // Get the object to place
      int object_index = rand_int(0, sizeof(objects) / sizeof(objects[0]) - 1);
      struct object *object = &objects[object_index];

      // Add the object to the room
      rooms[i].objects[rooms[i].num_objects] = object;
      rooms[i].num_objects++;
    }
  }
}

// Function to print the haunted house
void print_haunted_house() {
  for (int i = 0; i < NUM_ROOMS; i++) {
    // Print the room name and description
    printf("Room %d: %s\n", i + 1, rooms[i].name);
    printf("%s\n", rooms[i].description);

    // Print the objects in the room
    if (rooms[i].num_objects > 0) {
      printf("Objects in the room:\n");
      for (int j = 0; j < rooms[i].num_objects; j++) {
        printf("  %s: %s\n", rooms[i].objects[j]->name, rooms[i].objects[j]->description);
      }
    } else {
      printf("There are no objects in this room.\n");
    }

    printf("\n");
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Place the objects in the rooms
  place_objects();

  // Print the haunted house
  print_haunted_house();

  return 0;
}