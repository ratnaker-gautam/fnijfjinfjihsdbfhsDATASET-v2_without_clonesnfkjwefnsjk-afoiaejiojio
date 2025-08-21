//Falcon-180B DATASET v1.0 Category: Text-Based Adventure Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
   // Initialize random seed
   srand(time(NULL));

   // Define variables
   int health = 100;
   int gold = 0;

   // Define functions
   void start() {
      printf("Welcome to the medieval adventure!\n");
      printf("You wake up in a small village with %d health points and %d gold coins.\n", health, gold);
      printf("What would you like to do?\n");
      printf("1. Explore the village\n");
      printf("2. Visit the blacksmith\n");
      printf("3. Enter the forest\n");
      printf("4. Quit\n");
      int choice;
      scanf("%d", &choice);

      switch(choice) {
         case 1:
            exploreVillage();
            break;
         case 2:
            visitBlacksmith();
            break;
         case 3:
            enterForest();
            break;
         case 4:
            exit(0);
         default:
            printf("Invalid choice.\n");
            start();
      }
   }

   void exploreVillage() {
      printf("You explore the village and find a hidden treasure!\n");
      gold += rand() % 10 + 1;
      printf("You now have %d gold coins.\n", gold);
      start();
   }

   void visitBlacksmith() {
      printf("You visit the blacksmith and buy a sword for %d gold coins.\n", gold);
      if(gold >= 10) {
         gold -= 10;
         printf("You now have %d gold coins and a sword.\n", gold);
      } else {
         printf("You do not have enough gold.\n");
      }
      start();
   }

   void enterForest() {
      printf("You enter the forest and encounter a dragon!\n");
      int attack = rand() % 10 + 1;
      int defense = rand() % 10 + 1;
      if(attack > defense) {
         printf("The dragon attacks you and deals %d damage!\n", attack - defense);
         health -= attack - defense;
         if(health <= 0) {
            printf("You have been defeated by the dragon.\n");
            exit(0);
         }
      } else {
         printf("You attack the dragon and deal %d damage!\n", defense - attack);
         health -= defense - attack;
         if(health <= 0) {
            printf("You have been defeated by the dragon.\n");
            exit(0);
         }
      }
      start();
   }
}