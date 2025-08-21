//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SURPRISE 100

int main() {
  int age = 30;
  int surprise = 0;
  char name[20];

  // Generate a surprise quote
  srand(time(NULL));
  int random_num = rand() % MAX_SURPRISE;
  switch (random_num) {
    case 0:
      surprise = "Oh my gosh, you're getting older!";
      break;
    case 1:
      surprise = "Happy birthday, young one!";
      break;
    case 2:
      surprise = "You're looking pretty spry for your age!";
      break;
    case 3:
      surprise = "Wow, you must have been eating your veggies!";
      break;
    case 4:
      surprise = "You're only as old as you feel!";
      break;
    case 5:
      surprise = "Aww, you're so cute!";
      break;
    default:
      surprise = "Surprise! You're getting older!";
      break;
  }

  // Print the surprise quote
  printf("Hey there, %s! I have a surprise for you...\n", name);
  printf("%s\n", surprise);

  // Ask for the user's name
  printf("What's your name? ");
  fgets(name, 20, stdin);

  // Print the user's name with the surprise quote
  printf("Hey there, %s! I have a surprise for you...\n", name);
  printf("%s\n", surprise);

  return 0;
}