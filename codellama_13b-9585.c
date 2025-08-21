//Code Llama-13B DATASET v1.0 Category: Online Examination System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_ANSWERS 4

// Struct to represent a question
typedef struct {
  char question[256];
  char answers[MAX_ANSWERS][256];
  int correct_answer;
} Question;

// Struct to represent a student
typedef struct {
  char name[256];
  int score;
  int answered_questions;
  int correct_answers;
  Question questions[MAX_QUESTIONS];
} Student;

// Function to print a question
void print_question(Question *q) {
  printf("%s\n", q->question);
  for (int i = 0; i < MAX_ANSWERS; i++) {
    printf("%d. %s\n", i + 1, q->answers[i]);
  }
}

// Function to check if a student answered a question correctly
int check_answer(Question *q, int answer) {
  return q->correct_answer == answer;
}

// Function to print a student's score
void print_score(Student *s) {
  printf("Name: %s\n", s->name);
  printf("Score: %d\n", s->score);
}

int main() {
  // Create a question
  Question q1;
  strcpy(q1.question, "What is the capital of France?");
  strcpy(q1.answers[0], "Paris");
  strcpy(q1.answers[1], "London");
  strcpy(q1.answers[2], "Berlin");
  strcpy(q1.answers[3], "Rome");
  q1.correct_answer = 0;

  // Create a student
  Student s1;
  strcpy(s1.name, "John Doe");
  s1.score = 0;
  s1.answered_questions = 0;
  s1.correct_answers = 0;

  // Ask the question
  print_question(&q1);

  // Get the student's answer
  int answer;
  printf("Enter your answer: ");
  scanf("%d", &answer);

  // Check if the answer is correct
  if (check_answer(&q1, answer)) {
    s1.score += 10;
    s1.correct_answers++;
    s1.answered_questions++;
  }

  // Print the student's score
  print_score(&s1);

  return 0;
}