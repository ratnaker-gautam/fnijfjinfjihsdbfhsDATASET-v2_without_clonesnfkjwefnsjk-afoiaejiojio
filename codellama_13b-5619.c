//Code Llama-13B DATASET v1.0 Category: Automated Fortune Teller ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FORTUNE_LEN 256

void print_fortune(const char *fortune) {
  printf("%s\n", fortune);
}

int main(void) {
  char fortune[MAX_FORTUNE_LEN];
  srand(time(NULL));

  switch (rand() % 10) {
    case 0:
      strcpy(fortune, "You will have a great day!");
      break;
    case 1:
      strcpy(fortune, "You will have a great week!");
      break;
    case 2:
      strcpy(fortune, "You will have a great month!");
      break;
    case 3:
      strcpy(fortune, "You will have a great year!");
      break;
    case 4:
      strcpy(fortune, "You will have a great decade!");
      break;
    case 5:
      strcpy(fortune, "You will have a great century!");
      break;
    case 6:
      strcpy(fortune, "You will have a great millennium!");
      break;
    case 7:
      strcpy(fortune, "You will have a great future!");
      break;
    case 8:
      strcpy(fortune, "You will have a great life!");
      break;
    case 9:
      strcpy(fortune, "You will have a great adventure!");
      break;
    default:
      strcpy(fortune, "You will have a great time!");
      break;
  }

  print_fortune(fortune);

  return 0;
}