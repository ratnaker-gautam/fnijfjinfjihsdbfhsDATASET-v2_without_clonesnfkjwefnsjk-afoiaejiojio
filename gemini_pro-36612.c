//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate the map
void generateMap(char map[][20])
{
  // Seed the random number generator
  srand(time(NULL));

  // Loop through each row and column of the map
  for (int i = 0; i < 20; i++)
  {
    for (int j = 0; j < 20; j++)
    {
      // Generate a random number between 0 and 100
      int randomNumber = rand() % 100;

      // If the random number is less than 25, place a tree on the map
      if (randomNumber < 25)
      {
        map[i][j] = 'T';
      }
      // If the random number is between 25 and 50, place a rock on the map
      else if (randomNumber < 50)
      {
        map[i][j] = 'R';
      }
      // Otherwise, place a space on the map
      else
      {
        map[i][j] = ' ';
      }
    }
  }
}

// Function to print the map
void printMap(char map[][20])
{
  // Loop through each row and column of the map
  for (int i = 0; i < 20; i++)
  {
    for (int j = 0; j < 20; j++)
    {
      // Print the character at the current position
      printf("%c", map[i][j]);
    }

    // Print a newline character at the end of each row
    printf("\n");
  }
}

// Function to get the player's next move
char getNextMove()
{
  // Prompt the user for their next move
  printf("Which direction would you like to move? (n, e, s, w): ");

  // Get the user's input
  char move;
  scanf(" %c", &move);

  // Return the user's input
  return move;
}

// Function to move the player
void movePlayer(char map[][20], int *playerRow, int *playerCol, char move)
{
  // Check if the player is trying to move off the map
  if (*playerRow == 0 && move == 'n')
  {
    printf("You can't move off the map!\n");
    return;
  }
  else if (*playerRow == 19 && move == 's')
  {
    printf("You can't move off the map!\n");
    return;
  }
  else if (*playerCol == 0 && move == 'w')
  {
    printf("You can't move off the map!\n");
    return;
  }
  else if (*playerCol == 19 && move == 'e')
  {
    printf("You can't move off the map!\n");
    return;
  }

  // Move the player in the specified direction
  switch (move)
  {
  case 'n':
    (*playerRow)--;
    break;
  case 'e':
    (*playerCol)++;
    break;
  case 's':
    (*playerRow)++;
    break;
  case 'w':
    (*playerCol)--;
    break;
  }
}

// Function to check if the player has won
int checkWin(char map[][20], int playerRow, int playerCol)
{
  // Check if the player is on the exit
  if (map[playerRow][playerCol] == 'E')
  {
    return 1;
  }
  else
  {
    return 0;
  }
}

int main()
{
  // Declare the map
  char map[20][20];

  // Generate the map
  generateMap(map);

  // Declare the player's row and column position
  int playerRow = 0;
  int playerCol = 0;

  // Print the map
  printMap(map);

  // While the player has not won
  while (!checkWin(map, playerRow, playerCol))
  {
    // Get the player's next move
    char move = getNextMove();

    // Move the player
    movePlayer(map, &playerRow, &playerCol, move);

    // Print the map
    printMap(map);
  }

  // Print a win message
  printf("Congratulations! You win!\n");

  return 0;
}