//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <limits.h>

#define MAX_LENGTH 1024
#define MAX_NUMBER 1000000

void print_num(int num) {
  if (num == 0) {
    printf("0\n");
    return;
  }

  char str[MAX_LENGTH];
  sprintf(str, "%d", num);
  printf("%s\n", str);
}

int main() {
  int num = 42;
  print_num(num);

  num = 666;
  print_num(num);

  num = 123456789;
  print_num(num);

  num = -987654321;
  print_num(num);

  num = (int)sqrt(MAX_NUMBER);
  print_num(num);

  num = (int)pow(2, 31);
  print_num(num);

  num = (int)floor(rand() % MAX_NUMBER);
  print_num(num);

  num = (int)ceil(rand() % MAX_NUMBER);
  print_num(num);

  num = (int)fmod(rand() % MAX_NUMBER, MAX_NUMBER);
  print_num(num);

  return 0;
}