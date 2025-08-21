//Gemma-7B DATASET v1.0 Category: Game ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

int main()
{
  // Define variables
  int health = 100;
  int ammo = 50;
  char weapon = 'a';

  // Start game loop
  while (health > 0 && ammo > 0)
  {
    // Display current status
    printf("Health: %d\n", health);
    printf("Ammo: %d\n", ammo);
    printf("Weapon: %c\n", weapon);

    // Choose an action
    int action = getchar();

    // Process action
    switch (action)
    {
      case 'f': // Fight
        // Subtract ammo and damage enemy
        ammo--;
        health--;
        printf("You fought and damaged the enemy.\n");
        break;
      case 'r': // Reload
        // If ammo is greater than 0, reload
        if (ammo > 0)
        {
          ammo++;
          printf("You reloaded your weapon.\n");
        }
        else
        {
          printf("You have no ammo to reload.\n");
        }
        break;
      case 'w': // Withdraw
        // If health is greater than 0, withdraw
        if (health > 0)
        {
          health++;
          printf("You rested and healed.\n");
        }
        else
        {
          printf("You are already at low health.\n");
        }
        break;
      default:
        printf("Invalid input.\n");
    }

    // Check if game is over
    if (health <= 0)
    {
      printf("Game over. You died.\n");
    }
    else if (ammo <= 0)
    {
      printf("Game over. You ran out of ammo.\n");
    }
  }

  return 0;
}