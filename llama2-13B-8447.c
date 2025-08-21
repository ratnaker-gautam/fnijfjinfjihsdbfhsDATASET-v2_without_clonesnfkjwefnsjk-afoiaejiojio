//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1024
#define MIN_VALUE -1000000
#define MAX_VALUE 1000000

int main() {
  int i, j, k;
  char str[MAX_LENGTH];
  char *p;
  long long int sum = 0;

  // Initialize the string with random characters
  for (i = 0; i < MAX_LENGTH; i++) {
    str[i] = (char)rand() % 26 + 'a';
  }

  // Find the first palindrome in the string
  for (i = 0; i < MAX_LENGTH; i++) {
    p = str + i;
    for (j = i; j < MAX_LENGTH; j++) {
      if (p[j] == p[i]) {
        sum++;
        if (sum == MAX_VALUE) {
          break;
        }
      } else {
        sum = 0;
      }
    }
    if (sum == MAX_VALUE) {
      break;
    }
  }

  // Print the palindrome
  for (k = 0; k < i; k++) {
    printf("%c", str[k]);
  }
  printf("\n");

  // Find the longest palindrome in the string
  for (i = 0; i < MAX_LENGTH; i++) {
    p = str + i;
    long long int len = 0;
    for (j = i; j < MAX_LENGTH; j++) {
      if (p[j] == p[i]) {
        len++;
      } else {
        break;
      }
    }
    if (len > len) {
      sum = len;
      i = j - 1;
    }
  }

  // Print the longest palindrome
  for (k = 0; k < i; k++) {
    printf("%c", str[k]);
  }
  printf("\n");

  return 0;
}