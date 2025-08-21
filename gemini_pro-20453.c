//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct question {
  char *question;
  char **options;
  int num_options;
  int correct_option;
};

struct exam {
  struct question *questions;
  int num_questions;
};

struct student {
  char *name;
  int score;
};

void print_question(struct question *question) {
  printf("%s\n", question->question);
  for (int i = 0; i < question->num_options; i++) {
    printf("%d. %s\n", i + 1, question->options[i]);
  }
}

int get_student_answer(struct question *question) {
  int answer;
  printf("Enter your answer (1-%d): ", question->num_options);
  scanf("%d", &answer);
  return answer;
}

void grade_exam(struct exam *exam, struct student *student) {
  student->score = 0;
  for (int i = 0; i < exam->num_questions; i++) {
    int answer = get_student_answer(&exam->questions[i]);
    if (answer == exam->questions[i].correct_option) {
      student->score++;
    }
  }
}

void print_results(struct student *student) {
  printf("Name: %s\n", student->name);
  printf("Score: %d\n", student->score);
}

int main() {
  srand(time(NULL));

  struct exam exam;
  exam.num_questions = 10;
  exam.questions = malloc(sizeof(struct question) * exam.num_questions);

  // Add questions to the exam
  exam.questions[0].question = "What is the capital of France?";
  exam.questions[0].options = malloc(sizeof(char *) * 4);
  exam.questions[0].options[0] = "Paris";
  exam.questions[0].options[1] = "London";
  exam.questions[0].options[2] = "Rome";
  exam.questions[0].options[3] = "Berlin";
  exam.questions[0].correct_option = 0;

  exam.questions[1].question = "What is the largest ocean in the world?";
  exam.questions[1].options = malloc(sizeof(char *) * 4);
  exam.questions[1].options[0] = "Pacific Ocean";
  exam.questions[1].options[1] = "Atlantic Ocean";
  exam.questions[1].options[2] = "Indian Ocean";
  exam.questions[1].options[3] = "Arctic Ocean";
  exam.questions[1].correct_option = 0;

  exam.questions[2].question = "What is the name of the tallest mountain in the world?";
  exam.questions[2].options = malloc(sizeof(char *) * 4);
  exam.questions[2].options[0] = "Mount Everest";
  exam.questions[2].options[1] = "K2";
  exam.questions[2].options[2] = "Kangchenjunga";
  exam.questions[2].options[3] = "Lhotse";
  exam.questions[2].correct_option = 0;

  exam.questions[3].question = "What is the name of the largest country in the world by land area?";
  exam.questions[3].options = malloc(sizeof(char *) * 4);
  exam.questions[3].options[0] = "Russia";
  exam.questions[3].options[1] = "Canada";
  exam.questions[3].options[2] = "China";
  exam.questions[3].options[3] = "United States";
  exam.questions[3].correct_option = 0;

  exam.questions[4].question = "What is the name of the largest city in the world by population?";
  exam.questions[4].options = malloc(sizeof(char *) * 4);
  exam.questions[4].options[0] = "Tokyo";
  exam.questions[4].options[1] = "Shanghai";
  exam.questions[4].options[2] = "Delhi";
  exam.questions[4].options[3] = "Mexico City";
  exam.questions[4].correct_option = 0;

  exam.questions[5].question = "What is the name of the currency used in the United States?";
  exam.questions[5].options = malloc(sizeof(char *) * 4);
  exam.questions[5].options[0] = "Dollar";
  exam.questions[5].options[1] = "Euro";
  exam.questions[5].options[2] = "Pound";
  exam.questions[5].options[3] = "Yen";
  exam.questions[5].correct_option = 0;

  exam.questions[6].question = "What is the name of the inventor of the telephone?";
  exam.questions[6].options = malloc(sizeof(char *) * 4);
  exam.questions[6].options[0] = "Alexander Graham Bell";
  exam.questions[6].options[1] = "Thomas Edison";
  exam.questions[6].options[2] = "Nikola Tesla";
  exam.questions[6].options[3] = "Benjamin Franklin";
  exam.questions[6].correct_option = 0;

  exam.questions[7].question = "What is the name of the first person to walk on the moon?";
  exam.questions[7].options = malloc(sizeof(char *) * 4);
  exam.questions[7].options[0] = "Neil Armstrong";
  exam.questions[7].options[1] = "Buzz Aldrin";
  exam.questions[7].options[2] = "Alan Shepard";
  exam.questions[7].options[3] = "Yuri Gagarin";
  exam.questions[7].correct_option = 0;

  exam.questions[8].question = "What is the name of the largest planet in the solar system?";
  exam.questions[8].options = malloc(sizeof(char *) * 4);
  exam.questions[8].options[0] = "Jupiter";
  exam.questions[8].options[1] = "Saturn";
  exam.questions[8].options[2] = "Uranus";
  exam.questions[8].options[3] = "Neptune";
  exam.questions[8].correct_option = 0;

  exam.questions[9].question = "What is the name of the smallest planet in the solar system?";
  exam.questions[9].options = malloc(sizeof(char *) * 4);
  exam.questions[9].options[0] = "Mercury";
  exam.questions[9].options[1] = "Venus";
  exam.questions[9].options[2] = "Mars";
  exam.questions[9].options[3] = "Pluto";
  exam.questions[9].correct_option = 0;

  // Create a student
  struct student student;
  student.name = "John Doe";

  // Grade the exam
  grade_exam(&exam, &student);

  // Print the results
  print_results(&student);

  // Free the memory allocated for the exam and the student
  for (int i = 0; i < exam.num_questions; i++) {
    free(exam.questions[i].question);
    for (int j = 0; j < exam.questions[i].num_options; j++) {
      free(exam.questions[i].options[j]);
    }
    free(exam.questions[i].options);
  }
  free(exam.questions);
  free(student.name);

  return 0;
}