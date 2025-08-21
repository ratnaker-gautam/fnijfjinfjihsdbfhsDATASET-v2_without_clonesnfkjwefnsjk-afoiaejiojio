//Code Llama-13B DATASET v1.0 Category: Online Examination System ; Style: cheerful
void main() {
  // Declare variables
  int score;
  char name[20];
  char option;

  // Greet the user
  printf("Welcome to the Cheerful C Examination System!\n");

  // Ask for user name
  printf("Please enter your name: ");
  scanf("%s", name);

  // Print the menu
  printf("\n");
  printf("Menu: \n");
  printf("1. English\n");
  printf("2. Math\n");
  printf("3. Science\n");
  printf("4. Computer Science\n");
  printf("5. Exit\n");
  printf("Choose an option: ");

  // Get user input
  scanf("%c", &option);

  // Evaluate user input
  switch (option) {
    case '1':
      score = english_exam();
      break;
    case '2':
      score = math_exam();
      break;
    case '3':
      score = science_exam();
      break;
    case '4':
      score = computer_science_exam();
      break;
    case '5':
      printf("Thank you for using the Cheerful C Examination System!\n");
      return 0;
  }

  // Print the result
  printf("Your score is %d out of 100!\n", score);
  printf("Congratulations! You're a genius!\n");

  return 0;
}

// Functions to evaluate exams
int english_exam() {
  // Ask for questions
  printf("1. What is the capital of France?\n");
  printf("A) Paris\n");
  printf("B) London\n");
  printf("C) Rome\n");
  printf("D) Berlin\n");
  printf("Answer: ");

  // Get user input
  char answer;
  scanf("%c", &answer);

  // Evaluate answer
  if (answer == 'A') {
    return 10;
  } else {
    return 0;
  }
}

int math_exam() {
  // Ask for questions
  printf("1. What is the value of 2^3?\n");
  printf("A) 2\n");
  printf("B) 4\n");
  printf("C) 8\n");
  printf("D) 16\n");
  printf("Answer: ");

  // Get user input
  char answer;
  scanf("%c", &answer);

  // Evaluate answer
  if (answer == 'D') {
    return 10;
  } else {
    return 0;
  }
}

int science_exam() {
  // Ask for questions
  printf("1. What is the boiling point of water?\n");
  printf("A) 100 degrees Celsius\n");
  printf("B) 212 degrees Fahrenheit\n");
  printf("C) 373 degrees Kelvin\n");
  printf("D) 1000 degrees Rankine\n");
  printf("Answer: ");

  // Get user input
  char answer;
  scanf("%c", &answer);

  // Evaluate answer
  if (answer == 'B') {
    return 10;
  } else {
    return 0;
  }
}

int computer_science_exam() {
  // Ask for questions
  printf("1. What is the purpose of a computer?\n");
  printf("A) To store data\n");
  printf("B) To process data\n");
  printf("C) To communicate with other computers\n");
  printf("D) To store and process data\n");
  printf("Answer: ");

  // Get user input
  char answer;
  scanf("%c", &answer);

  // Evaluate answer
  if (answer == 'B') {
    return 10;
  } else {
    return 0;
  }
}