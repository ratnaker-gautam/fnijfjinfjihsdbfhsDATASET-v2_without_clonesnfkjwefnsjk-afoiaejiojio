//Code Llama-13B DATASET v1.0 Category: Online Examination System ; Style: authentic
// Online Examination System
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 100
#define MAX_ANSWERS 5

// Question structure
struct question {
  char question[50];
  char answers[MAX_ANSWERS][50];
  char correct_answer[50];
};

// User structure
struct user {
  char name[50];
  int score;
  struct question questions[MAX_QUESTIONS];
};

// Function prototypes
void create_questions();
void start_exam(struct user* user);
void show_results(struct user* user);

// Main function
int main() {
  struct user user;
  strcpy(user.name, "John Doe");
  user.score = 0;

  // Create questions
  create_questions();

  // Start exam
  start_exam(&user);

  // Show results
  show_results(&user);

  return 0;
}

// Function to create questions
void create_questions() {
  struct question questions[MAX_QUESTIONS];
  for (int i = 0; i < MAX_QUESTIONS; i++) {
    strcpy(questions[i].question, "Question #");
    strcpy(questions[i].answers[0], "Answer 1");
    strcpy(questions[i].answers[1], "Answer 2");
    strcpy(questions[i].answers[2], "Answer 3");
    strcpy(questions[i].answers[3], "Answer 4");
    strcpy(questions[i].answers[4], "Answer 5");
    strcpy(questions[i].correct_answer, "Correct Answer");
  }
}

// Function to start exam
void start_exam(struct user* user) {
  for (int i = 0; i < MAX_QUESTIONS; i++) {
    // Display question
    printf("%s\n", user->questions[i].question);

    // Display answers
    for (int j = 0; j < MAX_ANSWERS; j++) {
      printf("%d. %s\n", j + 1, user->questions[i].answers[j]);
    }

    // Get user input
    char user_input[50];
    scanf("%s", user_input);

    // Check if answer is correct
    if (strcmp(user_input, user->questions[i].correct_answer) == 0) {
      user->score++;
    }
  }
}

// Function to show results
void show_results(struct user* user) {
  printf("Results:\n");
  printf("Name: %s\n", user->name);
  printf("Score: %d\n", user->score);
}