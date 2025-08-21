//LLAMA2-13B DATASET v1.0 Category: Game ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_STRING_LENGTH 1024
#define MAX_ARRAY_SIZE 100

void generateRandomString(char *str, int len) {
  int i, j;
  for (i = 0; i < len; i++) {
    str[i] = 'a' + (rand() % 26);
  }
}

void generateRandomArray(int arr[], int len) {
  int i;
  for (i = 0; i < len; i++) {
    arr[i] = rand() % 10;
  }
}

void printRandomString(char *str) {
  int i;
  for (i = 0; i < strlen(str); i++) {
    printf("%c", str[i]);
  }
}

void printRandomArray(int arr[], int len) {
  int i;
  for (i = 0; i < len; i++) {
    printf("%d ", arr[i]);
  }
}

int main() {
  char str[MAX_STRING_LENGTH];
  int arr[MAX_ARRAY_SIZE];

  srand(time(NULL));

  generateRandomString(str, 20);
  generateRandomArray(arr, 10);

  printRandomString(str);
  printRandomArray(arr, 10);

  return 0;
}