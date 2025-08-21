//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void play_haunted_house(void)
{
  system("clear");
  printf("The cold wind whips through the crumbling facade of Thornfield Hall.\n");
  printf("You hear whispers in the corridors, echoes of footsteps, and the distant whine of a tortured soul.\n");
  printf("You cautiously step through the decaying wooden doorway, the scent of decay and desperation filling your senses.\n");

  // Randomly choose a direction
  int direction = rand() % 3;

  // Create a haunted object
  struct haunted_object
  {
    char name[20];
    int room_num;
  } haunted_objects[5] = {
    {"The Bloody Countess", 1},
    {"The Rotting Corpse", 2},
    {"The Disembodied Hand", 3},
    {"The Bloodstained Portrait", 4},
    {"The Screaming Phantom", 5}
  };

  // Find the haunted object
  struct haunted_object *object = NULL;
  for (int i = 0; i < 5; i++)
  {
    if (direction == haunted_objects[i].room_num)
    {
      object = &haunted_objects[i];
      break;
    }
  }

  // Interact with the haunted object
  if (object)
  {
    printf("You encounter %s. %s\n", object->name, object->name);
    printf("What do you do? (Press 1 to flee, 2 to confront)\n");

    int choice = getchar();

    switch (choice)
    {
      case 1:
        printf("You flee in terror, leaving the haunted object behind.\n");
        break;
      case 2:
        printf("You confront the haunted object, and a terrifying battle ensues.\n");
        break;
    }
  }
  else
  {
    printf("There is no haunted object in this room. You cautiously explore, but find nothing.\n");
  }

  printf("You leave Thornfield Hall, the echoes of your footsteps fading into the night.\n");
  system("pause");
}

int main(void)
{
  play_haunted_house();

  return 0;
}