//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 100
#define MAX_ANSWERS 4

typedef struct {
  char question[1024];
  char answers[MAX_ANSWERS][1024];
  int correct_answer;
} Question;

Question questions[MAX_QUESTIONS];

int main() {
  int num_questions = 0;
  int score = 0;
  int i, j;

  // Load questions from file
  FILE *fp = fopen("questions.txt", "r");
  if (fp == NULL) {
    perror("Error opening questions file");
    return EXIT_FAILURE;
  }

  while (fgets(questions[num_questions].question, sizeof(questions[num_questions].question), fp) != NULL) {
    for (i = 0; i < MAX_ANSWERS; i++) {
      fgets(questions[num_questions].answers[i], sizeof(questions[num_questions].answers[i]), fp);
      if (questions[num_questions].answers[i][0] == '*') {
        questions[num_questions].correct_answer = i;
      }
    }
    num_questions++;
  }
  fclose(fp);

  // Shuffle questions
  srand(time(NULL));
  for (i = 0; i < num_questions; i++) {
    int j = rand() % num_questions;
    Question temp = questions[i];
    questions[i] = questions[j];
    questions[j] = temp;
  }

  // Administer exam
  for (i = 0; i < num_questions; i++) {
    printf("%s\n", questions[i].question);
    for (j = 0; j < MAX_ANSWERS; j++) {
      printf("%d. %s\n", j + 1, questions[i].answers[j]);
    }

    int answer;
    printf("Enter your answer: ");
    scanf("%d", &answer);

    if (answer == questions[i].correct_answer) {
      score++;
    }
  }

  // Print results
  printf("Your score is %d out of %d\n", score, num_questions);

  return EXIT_SUCCESS;
}