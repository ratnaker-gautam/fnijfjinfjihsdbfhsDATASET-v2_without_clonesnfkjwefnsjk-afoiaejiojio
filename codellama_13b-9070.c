//Code Llama-13B DATASET v1.0 Category: Online Examination System ; Style: interoperable
/*
 * Unique C Online Examination System example program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 100
#define MAX_ANSWERS 10

// Structure to store a question
typedef struct {
  char question[100];
  char answer[10];
} Question;

// Function to generate a random question
void generateQuestion(Question *question) {
  // Generate a random number between 1 and 10
  int number = rand() % 10 + 1;

  // Generate a random operator (+, -, *, /)
  char operator = "*/+-"[rand() % 4];

  // Generate two random numbers between 1 and 10
  int num1 = rand() % 10 + 1;
  int num2 = rand() % 10 + 1;

  // Create the question string
  sprintf(question->question, "%d %c %d = ", num1, operator, num2);

  // Calculate the answer
  int answer = 0;
  switch (operator) {
    case '+':
      answer = num1 + num2;
      break;
    case '-':
      answer = num1 - num2;
      break;
    case '*':
      answer = num1 * num2;
      break;
    case '/':
      answer = num1 / num2;
      break;
  }

  // Set the answer
  sprintf(question->answer, "%d", answer);
}

// Function to check if the answer is correct
int checkAnswer(Question *question, char *answer) {
  return strcmp(question->answer, answer) == 0;
}

// Function to display the question
void displayQuestion(Question *question) {
  printf("%s\n", question->question);
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Array to store the questions
  Question questions[MAX_QUESTIONS];

  // Generate the questions
  for (int i = 0; i < MAX_QUESTIONS; i++) {
    generateQuestion(&questions[i]);
  }

  // Display the questions
  for (int i = 0; i < MAX_QUESTIONS; i++) {
    displayQuestion(&questions[i]);
  }

  // Get the answers from the user
  char answer[MAX_ANSWERS];
  for (int i = 0; i < MAX_QUESTIONS; i++) {
    printf("Enter the answer for question %d: ", i + 1);
    scanf("%s", answer);

    // Check if the answer is correct
    if (checkAnswer(&questions[i], answer)) {
      printf("Correct!\n");
    } else {
      printf("Incorrect.\n");
    }
  }

  return 0;
}