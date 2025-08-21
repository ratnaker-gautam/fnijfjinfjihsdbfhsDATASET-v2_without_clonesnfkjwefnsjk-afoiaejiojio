//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 10
#define MAX_ANSWERS 4

typedef struct Question {
  char *question;
  char **answers;
  int correctAnswer;
} Question;

Question questions[MAX_QUESTIONS] = {
  {"What is the meaning of the word 'entrepreneur'?", {"a. Business owner", "b. Teacher", "c. Engineer", "d. Lawyer"}, 1},
  {"Which scientist invented the theory of relativity?", {"a. Albert Einstein", "b. Isaac Newton", "c. Charles Darwin", "d. Galileo Galilei"}, 2},
  {"Which planet is the largest?", {"a. Earth", "b. Mars", "c. Jupiter", "d. Saturn"}, 3},
  {"What is the capital of France?", {"a. Paris", "b. Rome", "c. Lyon", "d. Marseille"}, 4},
  {"Which animal is known for its sharp hearing?", {"a. Dog", "b. Cat", "c. Tiger", "d. Bat"}, 5},
  {"Which scientist developed the theory of quantum mechanics?", {"a. Albert Einstein", "b. Isaac Newton", "c. Max Planck", "d. Galileo Galilei"}, 6},
  {"Which artist painted the Mona Lisa?", {"a. Leonardo da Vinci", "b. Michelangelo", "c. Raphael", "d. Titian"}, 7},
  {"What is the most populous continent?", {"a. Asia", "b. North America", "c. Africa", "d. South America"}, 8},
  {"Which type of music is characterized by a strong beat and a repetitive structure?", {"a. Rock", "b. Pop", "c. Classical", "d. Hip-hop"}, 9},
  {"Which fruit is the largest?", {"a. Orange", "b. Apple", "c. Banana", "d. Watermelon"}, 10}
};

int main() {
  // Shuffle the questions
  srand(time(NULL));
  for (int i = 0; i < MAX_QUESTIONS; i++) {
    int index = rand() % MAX_QUESTIONS;
    Question tmp = questions[i];
    questions[i] = questions[index];
    questions[index] = tmp;
  }

  // Print the questions
  for (int i = 0; i < MAX_QUESTIONS; i++) {
    printf("%s\n", questions[i].question);

    // Print the answers
    for (int j = 0; j < MAX_ANSWERS; j++) {
      printf("%s\n", questions[i].answers[j]);
    }

    // Get the user's answer
    char answer;
    printf("Enter your answer: ");
    scanf("%c", &answer);

    // Check if the answer is correct
    if (answer == questions[i].correctAnswer) {
      printf("Correct!\n");
    } else {
      printf("Incorrect. The correct answer is: %c\n", questions[i].correctAnswer);
    }
  }

  return 0;
}