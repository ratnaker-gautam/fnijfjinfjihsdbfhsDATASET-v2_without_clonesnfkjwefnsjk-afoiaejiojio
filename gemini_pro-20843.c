//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
  // Initialize the game state
  int player_x = WIDTH / 2;
  int player_y = HEIGHT - 1;
  int player_lives = 3;
  int player_score = 0;

  int invaders_x[10] = {0, 10, 20, 30, 40, 50, 60, 70, 80, 90};
  int invaders_y[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
  int invaders_alive = 10;

  int bullets_x[100] = {0};
  int bullets_y[100] = {0};
  int bullets_alive = 0;

  // Seed the random number generator
  srand(time(NULL));

  // Game loop
  while (player_lives > 0 && invaders_alive > 0) {
    // Handle player input
    char input = getchar();
    switch (input) {
      case 'a':
        player_x--;
        break;
      case 'd':
        player_x++;
        break;
      case ' ':
        // Fire a bullet
        if (bullets_alive < 100) {
          bullets_x[bullets_alive] = player_x;
          bullets_y[bullets_alive] = player_y - 1;
          bullets_alive++;
        }
        break;
    }

    // Move the invaders
    for (int i = 0; i < invaders_alive; i++) {
      invaders_x[i] += rand() % 3 - 1;
      if (invaders_x[i] < 0 || invaders_x[i] >= WIDTH) {
        invaders_y[i]++;
        invaders_x[i] = rand() % WIDTH;
      }
    }

    // Move the bullets
    for (int i = 0; i < bullets_alive; i++) {
      bullets_y[i]--;
      if (bullets_y[i] < 0) {
        bullets_alive--;
        for (int j = i; j < bullets_alive; j++) {
          bullets_x[j] = bullets_x[j + 1];
          bullets_y[j] = bullets_y[j + 1];
        }
      }
    }

    // Check for collisions
    for (int i = 0; i < invaders_alive; i++) {
      for (int j = 0; j < bullets_alive; j++) {
        if (bullets_x[j] == invaders_x[i] && bullets_y[j] == invaders_y[i]) {
          // Invader hit!
          invaders_alive--;
          player_score += 100;
          for (int k = i; k < invaders_alive; k++) {
            invaders_x[k] = invaders_x[k + 1];
            invaders_y[k] = invaders_y[k + 1];
          }
          for (int k = j; k < bullets_alive; k++) {
            bullets_x[k] = bullets_x[k + 1];
            bullets_y[k] = bullets_y[k + 1];
          }
          bullets_alive--;
          break;
        }
      }
    }

    for (int i = 0; i < invaders_alive; i++) {
      if (invaders_y[i] == player_y && invaders_x[i] == player_x) {
        // Player hit!
        player_lives--;
        invaders_x[i] = rand() % WIDTH;
        invaders_y[i] = 0;
      }
    }

    // Draw the game state
    printf("\n\n");
    for (int y = 0; y < HEIGHT; y++) {
      for (int x = 0; x < WIDTH; x++) {
        if (x == player_x && y == player_y) {
          printf("P");
        } else if (y == 0) {
          printf("=");
        } else {
          int found = 0;
          for (int i = 0; i < invaders_alive; i++) {
            if (x == invaders_x[i] && y == invaders_y[i]) {
              printf("I");
              found = 1;
              break;
            }
          }
          if (!found) {
            for (int i = 0; i < bullets_alive; i++) {
              if (x == bullets_x[i] && y == bullets_y[i]) {
                printf("|");
                found = 1;
                break;
              }
            }
          }
          if (!found) {
            printf(" ");
          }
        }
      }
      printf("\n");
    }

    printf("Lives: %d\n", player_lives);
    printf("Score: %d\n", player_score);
  }

  // Game over
  if (player_lives == 0) {
    printf("Game over! You lose!\n");
  } else {
    printf("Game over! You win!\n");
  }

  return 0;
}