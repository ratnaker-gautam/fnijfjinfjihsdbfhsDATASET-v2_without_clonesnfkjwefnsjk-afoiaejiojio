//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Structure to represent a question
typedef struct Question {
  char *question;
  char *options[4];
  int correct_answer;
} Question;

// Array of questions
Question questions[] = {
  {
    "What is the capital of France?",
    {"Paris", "London", "Rome", "Berlin"},
    0
  },
  {
    "Who is the author of the book 'To Kill a Mockingbird'?",
    {"Harper Lee", "J.K. Rowling", "Jane Austen", "Ernest Hemingway"},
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
  },
  {
    "Who is the current President of the United States?",
    {"Joe Biden", "Donald Trump", "Barack Obama", "George W. Bush"},
    0
  }
};

// Function to shuffle the questions
void shuffle_questions(Question *questions, int n) {
  srand(time(NULL));
  for (int i = 0; i < n; i++) {
    int j = rand() % n;
    Question temp = questions[i];
    questions[i] = questions[j];
    questions[j] = temp;
  }
}

// Function to print the questions and options
void print_questions(Question *questions, int n) {
  for (int i = 0; i < n; i++) {
    printf("Q%d: %s\n", i + 1, questions[i].question);
    for (int j = 0; j < 4; j++) {
      printf("  %d. %s\n", j + 1, questions[i].options[j]);
    }
  }
}

// Function to get the user's answers
int *get_answers(int n) {
  int *answers = malloc(sizeof(int) * n);
  for (int i = 0; i < n; i++) {
    printf("Enter your answer for question %d (1-4): ", i + 1);
    scanf("%d", &answers[i]);
  }
  return answers;
}

// Function to check the user's answers
int check_answers(int *answers, Question *questions, int n) {
  int score = 0;
  for (int i = 0; i < n; i++) {
    if (answers[i] == questions[i].correct_answer) {
      score++;
    }
  }
  return score;
}

// Function to print the results
void print_results(int score, int n) {
  printf("Your score is %d/%d\n", score, n);
  if (score >= n / 2) {
    printf("Congratulations! You passed the exam.\n");
  } else {
    printf("Sorry, you failed the exam.\n");
  }
}

int main() {
  // Shuffle the questions
  shuffle_questions(questions, 5);

  // Print the questions and options
  print_questions(questions, 5);

  // Get the user's answers
  int *answers = get_answers(5);

  // Check the user's answers
  int score = check_answers(answers, questions, 5);

  // Print the results
  print_results(score, 5);

  return 0;
}