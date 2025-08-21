//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000
#define MAX_NUM 100

int main() {
  int nums[SIZE];
  int i, j, k, n, max_num, num;
  int sum = 0, count = 0;
  int max_sum = 0;
  int max_count = 0;
  int num_count = 0;
  int max_num_count = 0;
  int *num_ptr;

  srand(time(NULL));
  max_num = rand() % MAX_NUM + 1;

  for (i = 0; i < SIZE; i++) {
    nums[i] = rand() % MAX_NUM + 1;
  }

  for (i = 0; i < SIZE; i++) {
    sum += nums[i];
  }

  max_sum = sum;
  max_count = 1;

  for (i = 0; i < SIZE - 1; i++) {
    for (j = i + 1; j < SIZE; j++) {
      sum = 0;
      count = 0;

      for (k = i; k <= j; k++) {
        sum += nums[k];
        count++;

        if (sum > max_sum) {
          max_sum = sum;
          max_count = count;
        }

        if (sum > max_num_count * max_num) {
          max_num_count = count;
        }

        if (sum == max_num * count) {
          num_count = count;
        }
      }

      if (max_num_count > max_count) {
        max_count = max_num_count;
        max_num_count = 0;
      }

      if (num_count > max_num_count) {
        max_num_count = num_count;
      }
    }
  }

  printf("The maximum sum is: %d\n", max_sum);
  printf("The maximum count is: %d\n", max_count);
  printf("The maximum number count is: %d\n", max_num_count);

  return 0;
}