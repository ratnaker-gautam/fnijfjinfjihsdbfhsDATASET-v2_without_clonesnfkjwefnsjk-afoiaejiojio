//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: innovative
#include <stdio.h>
#include <math.h>

int main() {
  // Welcome message
  printf("Welcome to the Math Exercise Program!\n");
  printf("This program will test your knowledge of basic mathematical operations.\n\n");

  // Instructions
  printf("Instructions:\n");
  printf("1. You will be presented with a series of mathematical problems.\n");
  printf("2. Enter your answer for each problem.\n");
  printf("3. The program will check your answers and provide feedback.\n\n");

  // Questions
  int questions[] = {
    3 + 4,
    7 - 2,
    10 * 5,
    12 / 3,
    20 % 7,
    pow(2, 3),
    sqrt(16),
    log10(100),
    sin(0),
    cos(3.14159)
  };

  // Answers
  int answers[] = {
    7,
    5,
    50,
    4,
    6,
    8,
    4,
    2,
    0,
    -1
  };

  // Get user input
  int userAnswers[10];
  for (int i = 0; i < 10; i++) {
    printf("Question %d: %d\n", i + 1, questions[i]);
    scanf("%d", &userAnswers[i]);
  }

  // Check answers
  int correctAnswers = 0;
  for (int i = 0; i < 10; i++) {
    if (userAnswers[i] == answers[i]) {
      correctAnswers++;
    }
  }

  // Display results
  printf("\nResults:\n");
  printf("You answered %d out of 10 questions correctly.\n\n", correctAnswers);

  // Feedback
  if (correctAnswers == 10) {
    printf("Congratulations! You are a math whiz!\n");
  } else if (correctAnswers >= 7) {
    printf("Good job! You have a strong understanding of basic math.\n");
  } else if (correctAnswers >= 5) {
    printf("Not bad! You could use a little more practice.\n");
  } else {
    printf("Don't worry! With some practice, you'll get better.\n");
  }

  return 0;
}