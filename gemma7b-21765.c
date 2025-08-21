//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

int main() {
  system("clear");
  printf("You are in a labyrinth of twists and turns.\n");
  printf("A menacing voice echoes through the halls:\n");
  printf(" 'Prepare for the inevitable...'\n");

  // Create a random number between 1-5 to determine the direction of the voice.
  int direction = rand() % 5 + 1;

  // The voice direction determines what the next command will be.
  switch (direction) {
    case 1:
      printf("The voice whispers, 'Proceed straight ahead...'\n");
      break;
    case 2:
      printf("The voice commands, 'Turn right...'\n");
      break;
    case 3:
      printf("The voice screams, 'Turn left...'\n");
      break;
    case 4:
      printf("The voice cries, 'Go back...'\n");
      break;
    case 5:
      printf("The voice taunts, 'You are trapped...'\n");
      break;
  }

  // The player's next move is prompted.
  printf("What is your next move? (Please enter 'go straight', 'turn right', 'turn left', or 'go back'): ");

  // The player's input is read.
  char move = getchar();

  // The player's move is checked against the voice's command.
  if (move == 'g' && direction == 1) {
    printf("You continue straight ahead.\n");
  } else if (move == 'r' && direction == 2) {
    printf("You turn right.\n");
  } else if (move == 'l' && direction == 3) {
    printf("You turn left.\n");
  } else if (move == 'b' && direction == 4) {
    printf("You go back.\n");
  } else {
    printf("Invalid move. Please try again.\n");
  }

  // The game ends.
  return 0;
}