//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CURIOSITY 100

// Declare global variables
int curiosity_level = 0;
int current_question = 0;
char question_bank[100][100];
char answer_bank[100][100];

// Function to generate a random question
void generate_question() {
  int i, j;
  char random_question[100];

  // Generate a random index for the question bank
  i = (int)rand() % (sizeof(question_bank) / sizeof(question_bank[0]));

  // Build the question from the random index
  for (j = 0; j < 100; j++) {
    random_question[j] = question_bank[i][j];
  }

  // Print the question
  printf("Curious? %s\n", random_question);
}

// Function to generate a random answer
void generate_answer() {
  int i, j;
  char random_answer[100];

  // Generate a random index for the answer bank
  i = (int)rand() % (sizeof(answer_bank) / sizeof(answer_bank[0]));

  // Build the answer from the random index
  for (j = 0; j < 100; j++) {
    random_answer[j] = answer_bank[i][j];
  }

  // Print the answer
  printf("Answer: %s\n", random_answer);
}

// Main function
int main() {
  // Initialize the curiosity level to 0
  curiosity_level = 0;

  // Initialize the question and answer banks
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {
      question_bank[i][j] = '?';
      answer_bank[i][j] = '?';
    }
  }

  // Generate a random question and answer
  generate_question();
  generate_answer();

  // Loop until the user's curiosity is satisfied
  while (curiosity_level < MAX_CURIOSITY) {
    // Increment the curiosity level by 10 for each correct answer
    if (current_question == answer_bank[0][0]) {
      curiosity_level += 10;
    }

    // Print the next question and ask the user to answer
    printf("Next question: %s\n", question_bank[current_question][0]);
    scanf("%s", answer_bank[current_question]);

    // Update the current question and answer
    current_question++;

    // Check if the user has reached the maximum curiosity level
    if (curiosity_level >= MAX_CURIOSITY) {
      break;
    }
  }

  // Print the final answer
  if (current_question == answer_bank[0][0]) {
    printf("Final answer: %s\n", answer_bank[0]);
  } else {
    printf("You reached the maximum curiosity level without answering all the questions correctly. Better luck next time!\n");
  }

  return 0;
}