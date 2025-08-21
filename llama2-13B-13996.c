//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: scientific
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

void mergeSort(char *arr) {
  int i, j, k, n = strlen(arr);
  if (n <= 1) return;
  char *left = arr;
  char *right = arr + n - 1;
  char *mid = arr + n / 2;

  mergeSort(left);
  mergeSort(right);
  merge(left, right, mid);
}

void merge(char *left, char *right, char *mid) {
  int i, j, k = 0;
  char left_buffer[1024], right_buffer[1024];

  while (i = strcspn(left, " \t\n"), j = strcspn(right, " \t\n")) {
    if (i > j) {
      strcpy(right_buffer, right + j);
      right += j;
    } else {
      strcpy(left_buffer, left + i);
      left += i;
    }
    if (k < 1024) {
      right_buffer[k++] = left_buffer[k++];
    }
  }
  while (left < mid && right < mid) {
    if (*left <= *right) {
      left_buffer[k++] = *left++;
    } else {
      right_buffer[k++] = *right++;
    }
  }
  while (left < mid) {
    left_buffer[k++] = *left++;
  }
  while (right < mid) {
    right_buffer[k++] = *right++;
  }
  strcat(mid, left_buffer);
  strcat(mid, right_buffer);
}

int main() {
  char str[1024];
  gets(str); // input string
  mergeSort(str); // sort the string
  printf("Sorted string: %s\n", str);
  return 0;
}