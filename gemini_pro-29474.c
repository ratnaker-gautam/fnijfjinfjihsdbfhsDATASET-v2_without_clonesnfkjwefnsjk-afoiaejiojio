//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 20
#define MAX_PASS_LEN 10
#define MAX_BUF_LEN 256

//Colors
#define RED   "\x1B[31m"
#define GRN   "\x1B[32m"
#define YEL   "\x1B[33m"
#define BLU   "\x1B[34m"
#define MAG   "\x1B[35m"
#define CYN   "\x1B[36m"
#define WHT   "\x1B[37m"
#define RESET "\x1B[0m"

//Functions
void splash(void);
int login(void);
void menu(void);
void play(void);
void scores(void);
void help(void);
void quit(void);

//Global Variables
char name[MAX_NAME_LEN];
char pass[MAX_PASS_LEN];
int score;

int main(void) {
  //Splash screen
  splash();

  //Login
  if (!login()) {
    printf(RED "Access Denied!" RESET "\n");
    return 1;
  }

  //Menu
  while (1) {
    menu();
    switch (getchar()) {
      case '1':
        play();
        break;
      case '2':
        scores();
        break;
      case '3':
        help();
        break;
      case '4':
        quit();
        return 0;
      default:
        printf(RED "Invalid Choice!" RESET "\n");
    }
  }

  return 0;
}

void splash(void) {
  char buf[MAX_BUF_LEN];
  FILE *fp;

  if ((fp = fopen("splash.txt", "r")) == NULL) {
    printf(RED "Splash screen not found!" RESET "\n");
    exit(1);
  }

  while (fgets(buf, MAX_BUF_LEN, fp) != NULL) {
    printf("%s", buf);
  }

  fclose(fp);
}

int login(void) {
  char buf[MAX_BUF_LEN];

  printf("Enter your name: ");
  scanf("%s", name);

  printf("Enter your password: ");
  scanf("%s", pass);

  //Check if name and password are correct
  if (strcmp(name, "admin") == 0 && strcmp(pass, "1234") == 0) {
    return 1;
  } else {
    return 0;
  }
}

void menu(void) {
  printf("\n" BLU "Welcome, %s!" RESET "\n", name);
  printf("1. Play Game\n");
  printf("2. Scores\n");
  printf("3. Help\n");
  printf("4. Quit\n");
  printf("Choice: ");
}

void play(void) {
  //Generate a random number between 1 and 100
  srand(time(NULL));
  int num = rand() % 100 + 1;

  //Get user's guess
  int guess;
  printf("Guess a number between 1 and 100: ");
  scanf("%d", &guess);

  //Check if guess is correct
  if (guess == num) {
    printf(GRN "Correct!" RESET "\n");
    score++;
  } else {
    printf(RED "Wrong!" RESET "\n");
  }
}

void scores(void) {
  printf("Your score is: %d\n", score);
}

void help(void) {
  printf("This is a simple game where you have to guess a number between 1 and 100.\n");
  printf("You have three guesses. If you guess correctly, you win a point.\n");
  printf("If you guess incorrectly, you lose a point.\n");
}

void quit(void) {
  printf("Goodbye, %s!\n", name);
}