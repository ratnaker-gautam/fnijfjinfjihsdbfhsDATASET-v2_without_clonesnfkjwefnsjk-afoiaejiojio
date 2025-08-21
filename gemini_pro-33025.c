//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 100
#define MAX_QUESTION_LENGTH 256
#define MAX_ANSWER_LENGTH 256
#define MAX_STUDENTS 100

typedef struct {
  char question[MAX_QUESTION_LENGTH];
  char answers[4][MAX_ANSWER_LENGTH];
  int correct_answer;
} Question;

typedef struct {
  char name[64];
  int score;
} Student;

Question questions[MAX_QUESTIONS];
Student students[MAX_STUDENTS];

int num_questions;
int num_students;

void load_questions() {
  FILE *fp = fopen("questions.txt", "r");
  if (fp == NULL) {
    printf("Error opening questions file.\n");
    exit(1);
  }

  char line[1024];
  while (fgets(line, sizeof(line), fp)) {
    char *question = strtok(line, "|");
    char *answers[4];
    for (int i = 0; i < 4; i++) {
      answers[i] = strtok(NULL, "|");
    }
    int correct_answer = atoi(strtok(NULL, "|"));

    strcpy(questions[num_questions].question, question);
    for (int i = 0; i < 4; i++) {
      strcpy(questions[num_questions].answers[i], answers[i]);
    }
    questions[num_questions].correct_answer = correct_answer;

    num_questions++;
  }

  fclose(fp);
}

void load_students() {
  FILE *fp = fopen("students.txt", "r");
  if (fp == NULL) {
    printf("Error opening students file.\n");
    exit(1);
  }

  char line[1024];
  while (fgets(line, sizeof(line), fp)) {
    char *name = strtok(line, "|");
    int score = atoi(strtok(NULL, "|"));

    strcpy(students[num_students].name, name);
    students[num_students].score = score;

    num_students++;
  }

  fclose(fp);
}

void start_exam() {
  srand(time(NULL));

  for (int i = 0; i < num_students; i++) {
    int correct_answers = 0;

    for (int j = 0; j < num_questions; j++) {
      int question_index = rand() % num_questions;

      printf("\nQuestion %d:\n", j + 1);
      printf("%s\n", questions[question_index].question);

      for (int k = 0; k < 4; k++) {
        printf("%d. %s\n", k + 1, questions[question_index].answers[k]);
      }

      int answer;
      printf("Enter your answer (1-4): ");
      scanf("%d", &answer);

      if (answer == questions[question_index].correct_answer) {
        correct_answers++;
      }
    }

    students[i].score = correct_answers;
  }
}

void show_results() {
  printf("\nExam Results:\n");

  for (int i = 0; i < num_students; i++) {
    printf("%s: %d\n", students[i].name, students[i].score);
  }
}

int main() {
  load_questions();
  load_students();
  start_exam();
  show_results();

  return 0;
}