//Code Llama-13B DATASET v1.0 Category: Online Examination System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 5

typedef struct {
  char question[256];
  char options[MAX_OPTIONS][256];
  char answer[256];
} Question;

Question questions[MAX_QUESTIONS];

int main() {
  int i, j;
  char answer[256];

  // Initialize questions
  for (i = 0; i < MAX_QUESTIONS; i++) {
    questions[i].question[0] = '\0';
    for (j = 0; j < MAX_OPTIONS; j++) {
      questions[i].options[j][0] = '\0';
    }
    questions[i].answer[0] = '\0';
  }

  // Load questions from file
  FILE *fp = fopen("questions.txt", "r");
  if (fp == NULL) {
    printf("Error opening file\n");
    return 1;
  }

  char line[256];
  i = 0;
  while (fgets(line, sizeof(line), fp) != NULL) {
    char *p = strtok(line, ",");
    strcpy(questions[i].question, p);
    for (j = 0; j < MAX_OPTIONS; j++) {
      p = strtok(NULL, ",");
      if (p == NULL) {
        break;
      }
      strcpy(questions[i].options[j], p);
    }
    p = strtok(NULL, ",");
    strcpy(questions[i].answer, p);
    i++;
  }
  fclose(fp);

  // Display questions and options
  for (i = 0; i < MAX_QUESTIONS; i++) {
    printf("%s\n", questions[i].question);
    for (j = 0; j < MAX_OPTIONS; j++) {
      printf("%d. %s\n", j + 1, questions[i].options[j]);
    }
    printf("Answer: ");
    scanf("%s", answer);
    if (strcmp(answer, questions[i].answer) == 0) {
      printf("Correct!\n");
    } else {
      printf("Incorrect, the correct answer is: %s\n", questions[i].answer);
    }
  }

  return 0;
}