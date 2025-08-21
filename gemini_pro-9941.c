//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the number of questions in the exam
#define NUM_QUESTIONS 10

// Define the maximum time allowed for the exam (in minutes)
#define EXAM_TIME 60

// Define the passing score for the exam
#define PASSING_SCORE 70

// Create a struct to store each question and its answer
typedef struct {
  char question[256];
  char answer[256];
} Question;

// Create an array of questions for the exam
Question questions[] = {
  {"What is the capital of France?", "Paris"},
  {"What is the largest ocean in the world?", "Pacific Ocean"},
  {"What is the chemical symbol for gold?", "Au"},
  {"Who is the author of the novel 'The Catcher in the Rye'?", "J.D. Salinger"},
  {"What is the name of the largest planet in our solar system?", "Jupiter"},
  {"What is the speed of light?", "299,792,458 meters per second"},
  {"What is the name of the theory that explains the origin of the universe?", "Big Bang Theory"},
  {"Who is the current president of the United States?", "Joe Biden"},
  {"What is the name of the largest river in the world?", "Nile River"},
  {"What is the name of the highest mountain in the world?", "Mount Everest"}
};

// Create a function to generate a random exam
void generate_exam(Question *questions, int num_questions, int *exam) {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random exam by selecting num_questions questions from the array of questions
  for (int i = 0; i < num_questions; i++) {
    int index = rand() % num_questions;
    exam[i] = index;
  }
}

// Create a function to take the exam
int take_exam(Question *questions, int *exam, int num_questions) {
  // Initialize the score to 0
  int score = 0;

  // Get the user's answers to the questions
  for (int i = 0; i < num_questions; i++) {
    printf("%s\n", questions[exam[i]].question);
    char answer[256];
    scanf("%s", answer);

    // Check if the user's answer is correct
    if (strcmp(answer, questions[exam[i]].answer) == 0) {
      score++;
    }
  }

  // Return the score
  return score;
}

// Create a function to grade the exam
char *grade_exam(int score) {
  // Check if the score is passing
  if (score >= PASSING_SCORE) {
    return "Pass";
  } else {
    return "Fail";
  }
}

// Create a function to print the exam results
void print_results(int score, char *grade) {
  // Print the score and grade
  printf("Your score is %d%%\n", score);
  printf("Your grade is %s\n", grade);
}

// Main function
int main() {
  // Generate a random exam
  int exam[NUM_QUESTIONS];
  generate_exam(questions, NUM_QUESTIONS, exam);

  // Take the exam
  int score = take_exam(questions, exam, NUM_QUESTIONS);

  // Grade the exam
  char *grade = grade_exam(score);

  // Print the results
  print_results(score, grade);

  return 0;
}