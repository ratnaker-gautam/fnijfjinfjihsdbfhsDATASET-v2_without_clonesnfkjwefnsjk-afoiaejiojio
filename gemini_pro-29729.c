//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: paranoid
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_ANSWERS 4

typedef struct {
  char question[100];
  char answers[MAX_ANSWERS][100];
  int correct_answer;
} Question;

typedef struct {
  char name[100];
  int score;
} Student;

int main() {
  srand(time(NULL));

  Question questions[MAX_QUESTIONS];
  Student students[100];

  // Load questions from file
  FILE *fp = fopen("questions.txt", "r");
  int num_questions = 0;
  while (fscanf(fp, "%s %s %s %s %d", questions[num_questions].question, questions[num_questions].answers[0], questions[num_questions].answers[1], questions[num_questions].answers[2], questions[num_questions].answers[3], &questions[num_questions].correct_answer) != EOF) {
    num_questions++;
  }
  fclose(fp);

  // Create students
  int num_students = 0;
  while (num_students < 100) {
    printf("Enter your name: ");
    scanf("%s", students[num_students].name);

    // Generate random score
    students[num_students].score = rand() % 100;

    num_students++;
  }

  // Conduct exam
  int current_question = 0;
  int num_answered = 0;
  while (current_question < num_questions) {
    // Print question and answers
    printf("%s", questions[current_question].question);
    for (int i = 0; i < MAX_ANSWERS; i++) {
      printf("%d. %s\n", i + 1, questions[current_question].answers[i]);
    }

    // Get student's answer
    int answer;
    do {
      printf("Enter your answer: ");
      scanf("%d", &answer);
    } while (answer < 1 || answer > MAX_ANSWERS);

    // Check answer
    if (answer == questions[current_question].correct_answer) {
      printf("Correct!\n");
      students[num_answered].score += 10;
    } else {
      printf("Wrong!\n");
    }

    current_question++;
    num_answered++;
  }

  // Print results
  printf("Results:\n");
  for (int i = 0; i < num_students; i++) {
    printf("%s: %d\n", students[i].name, students[i].score);
  }

  return 0;
}