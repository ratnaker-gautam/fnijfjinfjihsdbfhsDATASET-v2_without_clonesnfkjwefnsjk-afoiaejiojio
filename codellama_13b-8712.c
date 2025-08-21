//Code Llama-13B DATASET v1.0 Category: Online Examination System ; Style: rigorous
void main() {
  // Declare variables
  int i, j, k;
  char answer[100];
  char correct_answer[100];
  char user_answer[100];
  int score = 0;
  int num_questions = 10;

  // Initialize variables
  i = 0;
  j = 0;
  k = 0;
  answer[0] = '\0';
  correct_answer[0] = '\0';
  user_answer[0] = '\0';

  // Display welcome message
  printf("Welcome to the online examination system!\n");

  // Loop through all questions
  while (i < num_questions) {
    // Display question
    printf("Question %d:\n", i + 1);
    printf("What is the capital of France?\n");

    // Get user answer
    scanf("%s", user_answer);

    // Check answer
    if (strcmp(user_answer, "Paris") == 0) {
      score++;
    }

    // Display correct answer
    printf("Correct answer: %s\n", correct_answer);

    // Display score
    printf("Your current score: %d out of %d\n", score, num_questions);

    // Increment question number
    i++;
  }

  // Display final score
  printf("Your final score: %d out of %d\n", score, num_questions);

  // Exit program
  return 0;
}