//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of questions and students
#define MAX_QUESTIONS 100
#define MAX_STUDENTS 100

// Define the structure of a question
typedef struct {
  char question[100];
  char options[4][50];
  int correct_answer;
} Question;

// Define the structure of a student
typedef struct {
  char name[50];
  int score;
} Student;

// Define the array of questions
Question questions[MAX_QUESTIONS];

// Define the array of students
Student students[MAX_STUDENTS];

// Load the questions from a file
void load_questions(char *filename) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    perror("Error opening file");
    exit(1);
  }

  int i = 0;
  while (fscanf(fp, "%[^;];%[^;];%[^;];%[^;];%d\n", questions[i].question,
                questions[i].options[0], questions[i].options[1],
                questions[i].options[2], questions[i].options[3],
                &questions[i].correct_answer) != EOF) {
    i++;
  }

  fclose(fp);
}

// Load the students from a file
void load_students(char *filename) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    perror("Error opening file");
    exit(1);
  }

  int i = 0;
  while (fscanf(fp, "%[^;];%d\n", students[i].name, &students[i].score) !=
         EOF) {
    i++;
  }

  fclose(fp);
}

// Print the questions and options
void print_questions() {
  for (int i = 0; i < MAX_QUESTIONS; i++) {
    printf("%s\n", questions[i].question);
    for (int j = 0; j < 4; j++) {
      printf("%d. %s\n", j + 1, questions[i].options[j]);
    }
    printf("\n");
  }
}

// Get the student's answers
void get_answers(int *answers) {
  for (int i = 0; i < MAX_QUESTIONS; i++) {
    int answer;
    printf("Enter your answer for question %d: ", i + 1);
    scanf("%d", &answer);
    answers[i] = answer;
  }
}

// Grade the student's answers
int grade_answers(int *answers) {
  int score = 0;
  for (int i = 0; i < MAX_QUESTIONS; i++) {
    if (answers[i] == questions[i].correct_answer) {
      score++;
    }
  }
  return score;
}

// Print the student's score
void print_score(int score) {
  printf("Your score is %d out of %d.\n", score, MAX_QUESTIONS);
}

// Main function
int main() {
  // Load the questions and students from files
  load_questions("questions.txt");
  load_students("students.txt");

  // Print the questions and options
  print_questions();

  // Get the student's answers
  int answers[MAX_QUESTIONS];
  get_answers(answers);

  // Grade the student's answers
  int score = grade_answers(answers);

  // Print the student's score
  print_score(score);

  return 0;
}