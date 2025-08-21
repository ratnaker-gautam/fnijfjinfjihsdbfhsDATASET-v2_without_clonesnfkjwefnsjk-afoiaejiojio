//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUM 100
#define MAX_OPERATORS 100

int nums[MAX_NUM];
int operators[MAX_OPERATORS];
int num_operators;

void generate_operators() {
    int i;
    for (i = 0; i < MAX_NUM - 1; i++) {
        operators[num_operators] = i;
        num_operators++;
    }
}

void generate_random_array() {
    int i, j;
    for (i = 0; i < MAX_NUM; i++) {
        nums[i] = rand() % 100;
    }
}

void print_array(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void generate_random_operators() {
    int i, j;
    for (i = 0; i < num_operators; i++) {
        int op = rand() % 3;
        if (op == 0) {
            int k = rand() % MAX_NUM;
            operators[i] = k;
        } else if (op == 1) {
            int k = rand() % MAX_NUM;
            operators[i] = k;
        } else {
            int k = rand() % MAX_NUM;
            operators[i] = k;
        }
    }
}

int main() {
    int i, j, k;
    srand(time(NULL));
    generate_operators();
    generate_random_array();
    generate_random_operators();
    printf("Original Array: ");
    print_array(nums, MAX_NUM);
    int max_sum = 0;
    for (i = 0; i < num_operators; i++) {
        for (j = i + 1; j < num_operators; j++) {
            for (k = j + 1; k < num_operators; k++) {
                int sum = 0;
                int a = nums[operators[i]];
                int b = nums[operators[j]];
                int c = nums[operators[k]];
                if (a + b + c > 0) {
                    sum = a + b + c;
                }
                if (sum > max_sum) {
                    max_sum = sum;
                }
            }
        }
    }
    printf("Maximum sum: %d\n", max_sum);
    return 0;
}