//Gemma-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 10

void draw_oracle(int num) {
  system("clear");
  printf("-----------------------------------------\n");
  printf("           __ Oracle's Wisdom __\n");
  printf("-----------------------------------------\n");
  switch (num) {
    case 0:
      printf("The stars dance in harmony, bringing prosperity.\n");
      break;
    case 1:
      printf("A journey awaits, filled with mystery and adventure.\n");
      break;
    case 2:
      printf("Love blooms, bringing joy and happiness.\n");
      break;
    case 3:
      printf("Secrets lie hidden, waiting to be discovered.\n");
      break;
    case 4:
      printf("Financial gains beckon, but beware of pitfalls.\n");
      break;
    case 5:
      printf("Challenges arise, but you overcome with strength.\n");
      break;
    case 6:
      printf("A guardian spirit watches over you, protecting you from harm.\n");
      break;
    case 7:
      printf("The path unfolds, revealing hidden opportunities.\n");
      break;
    case 8:
      printf("Embrace the unknown, for greatness lies beyond.\n");
      break;
    case 9:
      printf("Love, wisdom, and abundance flow through your veins.\n");
      break;
    case 10:
      printf("May your dreams dance with reality, bringing happiness.\n");
      break;
  }
  printf("-----------------------------------------\n");
  printf("Please consult the Oracle again for further guidance.\n");
  printf("-----------------------------------------\n");
}

int main() {
  int num;
  srand(time(NULL));
  num = rand() % MAX_NUM;
  draw_oracle(num);
  return 0;
}