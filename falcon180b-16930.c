//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: active
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUM 100

int main() {
    int nums[MAX_NUM];
    int num_count = 0;
    int max_sum = 0;
    int curr_sum = 0;
    int i, j;

    // Initialize nums with random integers
    for (i = 0; i < MAX_NUM; i++) {
        nums[i] = rand() % 100;
        num_count++;
    }

    // Sort nums in descending order
    for (i = 0; i < num_count - 1; i++) {
        for (j = i + 1; j < num_count; j++) {
            if (nums[i] < nums[j]) {
                int temp = nums[i];
                nums[i] = nums[j];
                nums[j] = temp;
            }
        }
    }

    // Initialize curr_sum with the maximum integer
    curr_sum = nums[0];

    // Find the maximum sum of non-adjacent integers
    for (i = 1; i < num_count; i++) {
        curr_sum += nums[i];
        if (curr_sum > max_sum) {
            max_sum = curr_sum;
            curr_sum = nums[i];
        }
    }

    // Print the maximum sum and the corresponding integers
    printf("Maximum sum of non-adjacent integers: %d\n", max_sum);
    printf("Integers: ");
    for (i = 0; i < num_count; i++) {
        if (nums[i] == curr_sum) {
            printf("%d ", nums[i]);
            curr_sum += nums[++i];
        }
    }
    printf("\n");

    return 0;
}