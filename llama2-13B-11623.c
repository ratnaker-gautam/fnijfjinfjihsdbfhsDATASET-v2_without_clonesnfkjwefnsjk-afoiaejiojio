//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BRAVERY_LEVEL 5

int main() {
  int courage = 0;
  int challenge_level = 0;
  char challenge_type = ' ';

  printf("Welcome to the Brave Adventures! \n");

  while (1) {
    challenge_type = getchar();
    challenge_level = (challenge_type - 'A') * 10 + 1;

    if (challenge_level > BRAVERY_LEVEL) {
      courage = 0;
      printf("Ooh, that's a tough one! You're not brave enough yet...\n");
    } else {
      courage = 10;
      printf("Okay, let's see how brave you are! Here's your challenge: \n");
    }

    switch (challenge_type) {
      case 'A':
        courage -= 2;
        printf("You have to eat a spoonful of wasabi! \n");
        break;
      case 'B':
        courage -= 3;
        printf("You have to stare at a clown for 5 minutes! \n");
        break;
      case 'C':
        courage -= 5;
        printf("You have to sing the Macarena in public! \n");
        break;
      default:
        courage -= 1;
        printf("That's not a valid challenge. Try again! \n");
        break;
    }

    if (courage <= 0) {
      printf("You're not brave enough! Game over. \n");
      break;
    }
  }

  return 0;
}