//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* The Haunted House Simulator */

/* The player's position in the house */
int x, y;

/* The house's layout */
char house[10][10];

/* The player's inventory */
char inventory[10];

/* The game's state */
int game_over;

/* Function to initialize the game */
void init_game() {
  /* Set the player's position to the starting point */
  x = 0;
  y = 0;

  /* Initialize the house's layout */
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      house[i][j] = '.';
    }
  }

  /* Place the player in the house */
  house[x][y] = 'P';

  /* Initialize the player's inventory */
  for (int i = 0; i < 10; i++) {
    inventory[i] = '\0';
  }

  /* Set the game's state to "not over" */
  game_over = 0;
}

/* Function to print the game board */
void print_board() {
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      printf("%c ", house[i][j]);
    }
    printf("\n");
  }
}

/* Function to move the player */
void move_player(int dx, int dy) {
  /* Check if the player can move in the given direction */
  if (house[x + dx][y + dy] == '.' || house[x + dx][y + dy] == 'O') {
    /* Move the player in the given direction */
    house[x][y] = '.';
    x += dx;
    y += dy;
    house[x][y] = 'P';
  }
}

/* Function to pick up an item */
void pick_up_item(char item) {
  /* Check if the player is standing on the item */
  if (house[x][y] == item) {
    /* Add the item to the player's inventory */
    inventory[strlen(inventory)] = item;

    /* Remove the item from the house */
    house[x][y] = '.';
  }
}

/* Function to use an item */
void use_item(char item) {
  /* Check if the player has the item in their inventory */
  if (strchr(inventory, item) != NULL) {
    /* Use the item */
    switch (item) {
      case 'K':
        /* The key opens the door */
        house[x][y] = 'O';
        break;
      case 'L':
        /* The lantern lights up the room */
        for (int i = x - 1; i <= x + 1; i++) {
          for (int j = y - 1; j <= y + 1; j++) {
            if (house[i][j] == '.') {
              house[i][j] = 'L';
            }
          }
        }
        break;
    }

    /* Remove the item from the player's inventory */
    inventory[strchr(inventory, item) - inventory] = '\0';
  }
}

/* Function to check if the player has won */
int check_win() {
  /* Check if the player has the key and is standing on the door */
  if (strchr(inventory, 'K') != NULL && house[x][y] == 'O') {
    return 1;
  }

  /* Otherwise, the player has not won */
  return 0;
}

/* Function to check if the player has lost */
int check_lose() {
  /* Check if the player is standing on a monster */
  if (house[x][y] == 'M') {
    return 1;
  }

  /* Otherwise, the player has not lost */
  return 0;
}

/* Main game loop */
int main() {
  /* Initialize the game */
  init_game();

  /* Print the welcome message */
  printf("Welcome to the Haunted House Simulator!\n");

  /* Print the game board */
  print_board();

  /* Main game loop */
  while (!game_over) {
    /* Get the player's input */
    char input;
    scanf(" %c", &input);

    /* Handle the player's input */
    switch (input) {
      case 'w':
        /* Move the player up */
        move_player(-1, 0);
        break;
      case 's':
        /* Move the player down */
        move_player(1, 0);
        break;
      case 'a':
        /* Move the player left */
        move_player(0, -1);
        break;
      case 'd':
        /* Move the player right */
        move_player(0, 1);
        break;
      case 'p':
        /* Pick up an item */
        pick_up_item('K');
        pick_up_item('L');
        break;
      case 'u':
        /* Use an item */
        use_item('K');
        use_item('L');
        break;
      case 'q':
        /* Quit the game */
        game_over = 1;
        break;
    }

    /* Print the game board */
    print_board();

    /* Check if the player has won */
    if (check_win()) {
      /* Print the winning message */
      printf("You win!\n");

      /* Set the game's state to "over" */
      game_over = 1;
    }

    /* Check if the player has lost */
    if (check_lose()) {
      /* Print the losing message */
      printf("You lose!\n");

      /* Set the game's state to "over" */
      game_over = 1;
    }
  }

  /* Return 0 to indicate successful execution */
  return 0;
}