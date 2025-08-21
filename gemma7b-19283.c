//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main() {
  system("cls");
  srand(time(NULL));
  int n = rand() % 10 + 1;
  printf("Number of questions: %d", n);
  printf("\n");

  char **questions = (char**)malloc(n * sizeof(char*));
  for (int i = 0; i < n; i++) {
    questions[i] = (char*)malloc(256 * sizeof(char));
  }

  // Create questions
  for (int i = 0; i < n; i++) {
    questions[i] = "Question number %d:  Write a short answer for the following question:  \n\n";
  }

  // Print questions
  for (int i = 0; i < n; i++) {
    printf("%s", questions[i]);
  }

  // Get answers
  char **answers = (char**)malloc(n * sizeof(char*));
  for (int i = 0; i < n; i++) {
    answers[i] = (char*)malloc(256 * sizeof(char));
  }

  for (int i = 0; i < n; i++) {
    printf("Enter your answer for question number %d: ", i + 1);
    gets(answers[i]);
  }

  // Check answers
  int score = 0;
  for (int i = 0; i < n; i++) {
    if (strcmp(answers[i], questions[i]) == 0) {
      score++;
    }
  }

  // Print results
  printf("\nYour score: %d/%d", score, n);
  printf("\n");

  free(questions);
  free(answers);

  return 0;
}