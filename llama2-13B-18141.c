//LLAMA2-13B DATASET v1.0 Category: Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1024
#define ARRAY_SIZE 100

int main() {
    int i, j, k;
    char str[MAX_LENGTH];
    char arr[ARRAY_SIZE][MAX_LENGTH];
    int counts[ARRAY_SIZE];

    // Initialize arrays
    for (i = 0; i < ARRAY_SIZE; i++) {
        counts[i] = 0;
        strcpy(arr[i], "");
    }

    // Generate random strings
    for (i = 0; i < 100; i++) {
        srand(time(NULL));
        for (j = 0; j < MAX_LENGTH; j++) {
            char c = 'a' + (rand() % 26);
            strcat(arr[i], c);
        }
        counts[i]++;
    }

    // Print the arrays
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d: %s\n", i, arr[i]);
    }

    // Calculate the longest common prefix
    for (i = 1; i < ARRAY_SIZE; i++) {
        for (j = 0; j < i; j++) {
            if (strcmp(arr[i], arr[j]) == 0) {
                k = j;
                break;
            }
        }
        if (k != -1) {
            counts[i] = k + 1;
            break;
        }
    }

    // Print the longest common prefix
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d: %s (%d)\n", i, arr[i], counts[i]);
    }

    return 0;
}