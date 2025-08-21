//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
  // Mathemagical Adventure Begins!

  int num_of_dragons; // number of dragons to be slain
  double fire_breath_power; // power of dragons' fire breath
  float dragon_speed; // speed of dragons
  int treasure_chest_count; // number of treasure chests to be found

  // 1. Ask the user for input

  printf("Welcome, brave adventurer! You have been tasked with slaying %d dragons and collecting %d treasure chests.\n",
         &num_of_dragons, &treasure_chest_count);

  printf("The dragons' fire breath is so powerful that it can melt any armor and weapons. You must use your wits and cunning to defeat them.\n");

  printf("The dragons are speeding towards you at a rate of %f meters per second. You have %d seconds to react before they reach you.\n",
         &dragon_speed, &num_of_dragons);

  // 2. Calculate the distance between you and the dragons

  for (int i = 0; i < num_of_dragons; i++) {
    double distance = (double)i * dragon_speed * 1.5; // 1.5x the speed of the dragon
    printf("Dragon %d is %f meters away from you.\n", i + 1, distance);
  }

  // 3. Calculate the total treasure

  double total_treasure = 0;

  for (int i = 0; i < treasure_chest_count; i++) {
    total_treasure += (double)i * 100; // 100 gold coins per chest
  }

  printf("Your total treasure is %f gold coins.\n", total_treasure);

  // 4. Defeat the dragons and collect the treasure

  for (int i = 0; i < num_of_dragons; i++) {
    double dragon_health = 100; // starting health of each dragon

    while (dragon_health > 0) {
      double attack_power = (double)i * 5; // 5x the attack power of each dragon

      if (attack_power > dragon_health) {
        dragon_health = 0; // defeat the dragon
        printf("You have slain Dragon %d!\n", i + 1);
      } else {
        dragon_health -= attack_power; // subtract the attack power from the dragon's health
      }
    }
  }

  // 5. End the adventure

  printf("Congratulations, brave adventurer! You have defeated all %d dragons and collected %d treasure chests.\n",
         num_of_dragons, treasure_chest_count);

  return 0; // success!
}