//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAGIC_NUMBER 42

int main() {
  // Let's play a game of math! 🎉
  int score = 0;
  int correct = 0;
  int attempts = 0;

  // Generate a random math problem 🤔
  int op1 = rand() % 10 + 1;
  int op2 = rand() % 10 + 1;
  int op3 = rand() % 10 + 1;
  int res = op1 + op2 + op3;

  // Print the problem 📝
  printf("Here's your math problem:\n");
  printf("%d + %d + %d = ?\n", op1, op2, op3);

  // Get the user's answer 📝
  scanf("%d", &score);

  // Check if the answer is correct 🤔
  if (score == res) {
    correct++;
    printf("Correct! You got it right! 👏\n");
  } else {
    attempts++;
    printf("Oops, that's not correct. 😔 Try again! %d\n", score);
  }

  // Keep playing until you win! 🎉
  while (attempts < 5) {
    generate_problem();
  }

  // Print the final score 📝
  printf("You scored %d out of %d. 📝\n", correct, attempts);

  return 0;
}

void generate_problem() {
  // Generate a new random math problem 🤔
  int op1 = rand() % 10 + 1;
  int op2 = rand() % 10 + 1;
  int op3 = rand() % 10 + 1;
  int res = op1 + op2 + op3;

  // Print the problem 📝
  printf("Here's your new math problem:\n");
  printf("%d + %d + %d = ?\n", op1, op2, op3);
}