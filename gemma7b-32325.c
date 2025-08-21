//Gemma-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  srand(time(NULL));
  int num1 = rand() % 10;
  int num2 = rand() % 10;
  int num3 = rand() % 10;

  char sign1 = '+';
  char sign2 = '-';
  char sign3 = '*';

  switch (num1) {
    case 0:
      sign1 = ' ';
      break;
    case 1:
      sign1 = '+';
      break;
    case 2:
      sign1 = '-';
      break;
    case 3:
      sign1 = '*';
      break;
    case 4:
      sign1 = ' ';
      break;
    case 5:
      sign1 = '+';
      break;
    case 6:
      sign1 = '-';
      break;
    case 7:
      sign1 = '*';
      break;
    case 8:
      sign1 = ' ';
      break;
    case 9:
      sign1 = '+';
      break;
  }

  switch (num2) {
    case 0:
      sign2 = ' ';
      break;
    case 1:
      sign2 = '+';
      break;
    case 2:
      sign2 = '-';
      break;
    case 3:
      sign2 = '*';
      break;
    case 4:
      sign2 = ' ';
      break;
    case 5:
      sign2 = '+';
      break;
    case 6:
      sign2 = '-';
      break;
    case 7:
      sign2 = '*';
      break;
    case 8:
      sign2 = ' ';
      break;
    case 9:
      sign2 = '+';
      break;
  }

  switch (num3) {
    case 0:
      sign3 = ' ';
      break;
    case 1:
      sign3 = '+';
      break;
    case 2:
      sign3 = '-';
      break;
    case 3:
      sign3 = '*';
      break;
    case 4:
      sign3 = ' ';
      break;
    case 5:
      sign3 = '+';
      break;
    case 6:
      sign3 = '-';
      break;
    case 7:
      sign3 = '*';
      break;
    case 8:
      sign3 = ' ';
      break;
    case 9:
      sign3 = '+';
      break;
  }

  printf("Your fortune is: ");

  switch (num1) {
    case 0:
      printf("You will have a lucky day.");
      break;
    case 1:
      printf("You will have a good day.");
      break;
    case 2:
      printf("You will have a neutral day.");
      break;
    case 3:
      printf("You will have a bad day.");
      break;
    case 4:
      printf("You will have a lucky day.");
      break;
    case 5:
      printf("You will have a good day.");
      break;
    case 6:
      printf("You will have a neutral day.");
      break;
    case 7:
      printf("You will have a bad day.");
      break;
    case 8:
      printf("You will have a lucky day.");
      break;
    case 9:
      printf("You will have a good day.");
      break;
  }

  printf(", ");

  switch (num2) {
    case 0:
      printf("You will have a lucky day.");
      break;
    case 1:
      printf("You will have a good day.");
      break;
    case 2:
      printf("You will have a neutral day.");
      break;
    case 3:
      printf("You will have a bad day.");
      break;
    case 4:
      printf("You will have a lucky day.");
      break;
    case 5:
      printf("You will have a good day.");
      break;
    case 6:
      printf("You will have a neutral day.");
      break;
    case 7:
      printf("You will have a bad day.");
      break;
    case 8:
      printf("You will have a lucky day.");
      break;
    case 9:
      printf("You will have a good day.");
      break;
  }

  printf(", and ");

  switch (num3) {
    case 0:
      printf("You will have a lucky day.");
      break;
    case 1:
      printf("You will have a good day.");
      break;
    case 2:
      printf("You will have a neutral day.");
      break;
    case 3:
      printf("You will have a bad day.");
      break;
    case 4:
      printf("You will have a lucky day.");
      break;
    case 5:
      printf("You will have a good day.");
      break;
    case 6:
      printf("You will have a neutral day.");
      break;
    case 7:
      printf("You will have a bad day.");
      break;
    case 8:
      printf("You will have a lucky day.");
      break;
    case 9:
      printf("You will have a good day.");
      break;
  }

  printf(".\n");

  return 0;
}