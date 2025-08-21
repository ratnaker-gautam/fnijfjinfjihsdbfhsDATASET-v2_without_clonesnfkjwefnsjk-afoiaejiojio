//Code Llama-13B DATASET v1.0 Category: Online Examination System ; Style: Cyberpunk
/*
 * Cyberpunk Online Examination System
 *
 * Author: [Your Name]
 * Date: [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store information about a question
struct question {
  char* question;
  char* answer;
};

// Structure to store information about a student's answers
struct answer {
  int question_id;
  char* answer;
};

// Function to print a question
void print_question(struct question* question) {
  printf("%s\n", question->question);
}

// Function to print a student's answer
void print_answer(struct answer* answer) {
  printf("Answer: %s\n", answer->answer);
}

// Function to check if a student's answer is correct
int check_answer(struct question* question, struct answer* answer) {
  return strcmp(question->answer, answer->answer) == 0;
}

int main() {
  // Declare an array of questions
  struct question questions[] = {
    { "What is the capital of France?", "Paris" },
    { "What is the smallest planet in our solar system?", "Mercury" },
    { "What is the largest planet in our solar system?", "Jupiter" },
    { "What is the largest living thing on Earth?", "Blue whale" },
    { "What is the smallest living thing on Earth?", "Bacterium" },
  };

  // Declare an array of answers
  struct answer answers[] = {
    { 0, "Paris" },
    { 1, "Mercury" },
    { 2, "Jupiter" },
    { 3, "Blue whale" },
    { 4, "Bacterium" },
  };

  // Loop through the questions and print them
  for (int i = 0; i < 5; i++) {
    print_question(&questions[i]);
  }

  // Loop through the answers and print them
  for (int i = 0; i < 5; i++) {
    print_answer(&answers[i]);
  }

  // Loop through the questions and answers, checking if the answer is correct
  for (int i = 0; i < 5; i++) {
    if (check_answer(&questions[i], &answers[i])) {
      printf("Correct!\n");
    } else {
      printf("Incorrect!\n");
    }
  }

  return 0;
}