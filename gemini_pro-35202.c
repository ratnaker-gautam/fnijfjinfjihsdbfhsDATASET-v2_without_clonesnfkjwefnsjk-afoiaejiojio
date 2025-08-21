//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: cheerful
#include <stdio.h>

// Calculate the factorial of a number using recursion
int factorial(int n) {
  if (n == 0) {
    return 1;
  } else {
    return n * factorial(n - 1);
  }
}

// Print a cheerful message
void printCheerfulMessage() {
  printf("Hello there, sunshine!\n");
  printf("I hope you're having a great day!\n");
  printf("Remember, you're awesome and you can do anything you set your mind to!\n");
}

// Sing a happy song
void singHappySong() {
  printf("Happy, happy, joy, joy\n");
  printf("Happy, happy, joy, joy\n");
  printf("Happy, happy, joy, joy\n");
  printf("Happy, happy, joy, joy\n");
  printf("Happy, happy, joy, joy\n");
  printf("Happy, happy, joy, joy\n");
  printf("Happy, happy, joy, joy\n");
  printf("Happy, happy, joy, joy\n");
}

// Dance a little jig
void danceALittleJig() {
  printf("Step to the left, step to the right\n");
  printf("Step forward, step back\n");
  printf("Twirl around, clap your hands\n");
  printf("Jump up and down, shout \"Hooray!\" \n");
}

int main() {
  // Calculate the factorial of 5 using recursion
  int result = factorial(5);
  printf("The factorial of 5 is %d\n", result);

  // Print a cheerful message
  printCheerfulMessage();

  // Sing a happy song
  singHappySong();

  // Dance a little jig
  danceALittleJig();

  return 0;
}