//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to store question and answer
struct Question {
  char question[256];
  char answers[4][64];
  int correct_answer;
};

// Array of questions
struct Question questions[] = {
  {
    "What is the capital of France?",
    {"Paris", "London", "Berlin", "Rome"},
    0
  },
  {
    "What is the largest planet in the solar system?",
    {"Jupiter", "Saturn", "Uranus", "Neptune"},
    0
  },
  {
    "Who is the author of the novel 'To Kill a Mockingbird'?",
    {"Harper Lee", "Ernest Hemingway", "J.D. Salinger", "F. Scott Fitzgerald"},
    0
  },
  {
    "What is the chemical symbol for gold?",
    {"Au", "Ag", "Cu", "Fe"},
    0
  },
  {
    "What is the name of the largest ocean in the world?",
    {"Pacific Ocean", "Atlantic Ocean", "Indian Ocean", "Arctic Ocean"},
    0
  }
};

// Function to generate a random number
int generate_random_number(int min, int max) {
  return (rand() % (max - min + 1)) + min;
}

// Function to shuffle the questions
void shuffle_questions(struct Question *questions, int num_questions) {
  for (int i = 0; i < num_questions; i++) {
    int random_index = generate_random_number(i, num_questions - 1);

    // Swap the questions at the current index and the random index
    struct Question temp = questions[i];
    questions[i] = questions[random_index];
    questions[random_index] = temp;
  }
}

// Function to print the question and answers
void print_question(struct Question question) {
  printf("%s\n", question.question);

  for (int i = 0; i < 4; i++) {
    printf("%d. %s\n", i + 1, question.answers[i]);
  }
}

// Function to get the user's answer
int get_user_answer() {
  int answer;

  scanf("%d", &answer);

  return answer;
}

// Function to check if the user's answer is correct
int is_correct_answer(struct Question question, int answer) {
  return question.correct_answer == answer - 1;
}

// Function to print the results
void print_results(int num_questions, int num_correct_answers) {
  printf("You answered %d out of %d questions correctly.\n", num_correct_answers, num_questions);
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Shuffle the questions
  shuffle_questions(questions, sizeof(questions) / sizeof(struct Question));

  // Print the questions and get the user's answers
  int num_correct_answers = 0;

  for (int i = 0; i < sizeof(questions) / sizeof(struct Question); i++) {
    print_question(questions[i]);

    int answer = get_user_answer();

    if (is_correct_answer(questions[i], answer)) {
      num_correct_answers++;
    }
  }

  // Print the results
  print_results(sizeof(questions) / sizeof(struct Question), num_correct_answers);

  return 0;
}