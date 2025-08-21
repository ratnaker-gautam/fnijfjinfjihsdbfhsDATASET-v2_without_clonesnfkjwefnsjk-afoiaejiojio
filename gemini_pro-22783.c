//GEMINI-pro DATASET v1.0 Category: Educational ; Style: happy
// Hello, happy C programmer! Let's have a jolly good time coding!

#include <stdio.h>
#include <stdlib.h>

// Define the main function where our adventure begins!
int main() {
  // Let's declare our variables with a smile!
  int number = 42;  // Our magical number!
  char message[] = "Hello, world!"; // Our cheerful message!

  // Print our message with a cheerful "printf" statement!
  printf("**Hooray!** %s\n", message);

  // Let's play with loops and show some love!
  for (int i = 0; i < number; i++) {
    printf("**Yay!** Iteration %d\n", i + 1);
  }

  // Time for some conditional happiness!
  if (number > 10) {
    printf("**Wowzers!** Number is greater than 10!\n");
  } else {
    printf("**Oh well...** Number is not greater than 10.\n");
  }

  // Let's use a switch statement to spread some joy!
  switch (number) {
    case 42:
      printf("**Eureka!** You found the answer to life!\n");
      break;
    case 7:
      printf("**Lucky you!** 7 is a lucky number!\n");
      break;
    default:
      printf("**No worries!** Any number can bring happiness.\n");
  }

  // Let's create a happy array and fill it with joy!
  int happyArray[] = {1, 2, 3, 4, 5};
  for (int i = 0; i < sizeof(happyArray) / sizeof(happyArray[0]); i++) {
    printf("**Smile!** Array element %d is %d\n", i, happyArray[i]);
  }

  // Let's use a pointer to point at our happiness!
  int *ptr = &number;
  printf("**Ta-da!** The pointer points to %d\n", *ptr);

  // Time to say goodbye with a cheerful "return"!
  printf("**Farewell!** May your coding journey be filled with joy!\n");
  return 0;
}