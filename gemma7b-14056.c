//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYER_NAME_LENGTH 20

int main()
{
  // Initialization
  char player_name[MAX_PLAYER_NAME_LENGTH] = "";
  int player_hp = 100;
  int player_attack = 15;
  int player_defense = 5;
  int enemy_hp = 100;
  int enemy_attack = 20;
  int enemy_defense = 7;

  // Game Loop
  while (player_hp > 0 && enemy_hp > 0)
  {
    // Player's turn
    printf("Enter your move (attack, defend, heal): ");
    char move = getchar();

    switch (move)
    {
      case 'a':
        enemy_hp -= player_attack - enemy_defense;
        printf("You attacked the enemy for %d damage.\n", player_attack - enemy_defense);
        break;
      case 'd':
        player_hp += player_defense;
        printf("You defended and healed for %d HP.\n", player_defense);
        break;
      case 'h':
        if (player_hp < 100)
        {
          player_hp++;
          printf("You healed for %d HP.\n", player_hp - player_hp);
        }
        else
        {
          printf("You are already at full HP.\n");
        }
        break;
      default:
        printf("Invalid move.\n");
    }

    // Enemy's turn
    if (enemy_hp > 0)
    {
      player_hp -= enemy_attack - player_defense;
      printf("The enemy attacked you for %d damage.\n", enemy_attack - player_defense);
    }
  }

  // Game Over
  if (player_hp <= 0)
  {
    printf("Game Over. You lost.\n");
  }
  else
  {
    printf("Game Over. You won!\n");
  }

  return 0;
}