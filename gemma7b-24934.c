//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

void main() {
  int choice;
  char name[20];
  int inventory[10] = {0};
  int room = 1;
  int secret_key = 0;

  system("clear");
  printf("The wind whispers secrets through the crumbling towers of the forgotten city of Crumblingstone.\n");
  printf("You wake up with a start, the cold sweat on your brow and a strange feeling of dread.\n");
  printf("You have no memory of how you ended up in this forsaken place, only a sense of urgency.\n");

  while (1) {
    switch (room) {
      case 1:
        printf("You are in the crumbling main hall of Crumblingstone. There are two exits:\n");
        printf("1. A dusty corridor leading north.\n");
        printf("2. A boarded-up doorway in the east.\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
          case 1:
            room = 2;
            break;
          case 2:
            room = 3;
            break;
          default:
            printf("Invalid choice.\n");
            break;
        }

        break;
      case 2:
        printf("You have entered a cavernous room filled with ancient artifacts. You notice a rusty sword and a worn leather pouch.\n");

        printf("Do you want to take the sword (1) or the pouch (2)? ");
        scanf("%d", &choice);

        switch (choice) {
          case 1:
            inventory[0] = 1;
            room = 1;
            break;
          case 2:
            inventory[1] = 1;
            room = 1;
            break;
          default:
            printf("Invalid choice.\n");
            break;
        }

        break;
      case 3:
        printf("You have reached a secret chamber, where you find a hidden key.\n");
        secret_key = 1;
        room = 1;
        break;
    }

    if (secret_key) {
      printf("You have solved the mystery of Crumblingstone! You have won!");
      break;
    }
  }

  return 0;
}