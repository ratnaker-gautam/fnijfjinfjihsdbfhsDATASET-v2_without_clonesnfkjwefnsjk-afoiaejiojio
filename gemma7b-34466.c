//Gemma-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  time_t t;
  srand(time(&t));

  int num1 = rand() % 11;
  int num2 = rand() % 11;
  int num3 = rand() % 11;

  char sign1 = '+';
  char sign2 = '-';
  char sign3 = '=';

  switch (num1) {
    case 0:
      sign1 = 'A';
      break;
    case 1:
      sign1 = 'B';
      break;
    case 2:
      sign1 = 'C';
      break;
    case 3:
      sign1 = 'D';
      break;
    case 4:
      sign1 = 'E';
      break;
    case 5:
      sign1 = 'F';
      break;
    case 6:
      sign1 = 'G';
      break;
    case 7:
      sign1 = 'H';
      break;
    case 8:
      sign1 = 'I';
      break;
    case 9:
      sign1 = 'J';
      break;
    case 10:
      sign1 = 'K';
      break;
  }

  switch (num2) {
    case 0:
      sign2 = 'A';
      break;
    case 1:
      sign2 = 'B';
      break;
    case 2:
      sign2 = 'C';
      break;
    case 3:
      sign2 = 'D';
      break;
    case 4:
      sign2 = 'E';
      break;
    case 5:
      sign2 = 'F';
      break;
    case 6:
      sign2 = 'G';
      break;
    case 7:
      sign2 = 'H';
      break;
    case 8:
      sign2 = 'I';
      break;
    case 9:
      sign2 = 'J';
      break;
    case 10:
      sign2 = 'K';
      break;
  }

  switch (num3) {
    case 0:
      sign3 = 'A';
      break;
    case 1:
      sign3 = 'B';
      break;
    case 2:
      sign3 = 'C';
      break;
    case 3:
      sign3 = 'D';
      break;
    case 4:
      sign3 = 'E';
      break;
    case 5:
      sign3 = 'F';
      break;
    case 6:
      sign3 = 'G';
      break;
    case 7:
      sign3 = 'H';
      break;
    case 8:
      sign3 = 'I';
      break;
    case 9:
      sign3 = 'J';
      break;
    case 10:
      sign3 = 'K';
      break;
  }

  printf("Your lucky numbers are: %d, %d, and %d.\n", num1, num2, num3);
  printf("Your lucky signs are: %c, %c, and %c.\n", sign1, sign2, sign3);

  return 0;
}