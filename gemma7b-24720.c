//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void play_haunted_house(int seed) {
  srand(seed);
  int haunted_house_num = rand() % 10;
  switch (haunted_house_num) {
    case 0:
      printf("You find yourself in the dilapidated Blackwood Mansion, a place of sinister secrets and tormented souls.\n");
      break;
    case 1:
      printf("You hear whispers in the halls of the decaying Thornfield Hall, a testament to a tragic past.\n");
      break;
    case 2:
      printf("The oppressive atmosphere of the crumbling Greystone Manor wraps you in its clutches, and you feel an unsettling presence lurking nearby.\n");
      break;
    case 3:
      printf("The scent of decaying flesh and burning incense fills your senses in the haunted Grimsby Manor, a place of gruesome rituals and dark secrets.\n");
      break;
    case 4:
      printf("The oppressive atmosphere of the crumbling Stonebridge Hall suffocates you, and you hear voices chanting your name.\n");
      break;
    case 5:
      printf("You are trapped in the labyrinthine corridors of the ominous Blackwood Castle, a place of terrifying visions and ghostly apparitions.\n");
      break;
    case 6:
      printf("You find yourself in the eerie Thornhill Hall, where shadows dance and secrets whisper in your ear.\n");
      break;
    case 7:
      printf("You encounter a ghostly figure in the decaying Westley Manor, a victim of a gruesome fate.\n");
      break;
    case 8:
      printf("The sinister atmosphere of the haunted Blackwood Abbey surrounds you, and you feel an unsettling presence lurking nearby.\n");
      break;
    case 9:
      printf("The dilapidated Stonebridge Hall echoes with the cries of tormented souls, and you hear voices chanting your name.\n");
      break;
  }

  printf("Suddenly, a cold wind whips through the halls, and the hairs on your neck stand on end. You hear footsteps approaching, and your heart skips a beat.\n");

  int choice = rand() % 2;
  switch (choice) {
    case 0:
      printf("You freeze in terror, unable to move.\n");
      break;
    case 1:
      printf("You flee in terror, running towards the nearest exit.\n");
      break;
  }

  printf("The footsteps fade into the distance, and you breathe heavily. You are safe, for now at least. But you know that the haunted house is not done with you yet.\n");
}

int main() {
  play_haunted_house(time(NULL));
  return 0;
}