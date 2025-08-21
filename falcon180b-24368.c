//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 1000000

int main() {
    int i, j, n;
    char str[MAX_SIZE];
    double start_time, end_time;

    // Fill the string with random characters
    for (i = 0; i < MAX_SIZE; i++) {
        str[i] = rand() % 26 + 'a';
    }

    printf("String length: %d\n", strlen(str));

    // Measure the time it takes to reverse the string using recursion
    start_time = clock();
    for (n = 0; n < 10; n++) {
        reverse_string_recursive(str, strlen(str) - 1);
    }
    end_time = clock();
    printf("Time taken for recursive reversal: %.6f seconds\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);

    // Measure the time it takes to reverse the string using iteration
    start_time = clock();
    for (n = 0; n < 10; n++) {
        reverse_string_iterative(str, strlen(str) - 1);
    }
    end_time = clock();
    printf("Time taken for iterative reversal: %.6f seconds\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);

    return 0;
}

void reverse_string_recursive(char* str, int n) {
    if (n >= 0) {
        char temp = str[n];
        str[n] = str[0];
        str[0] = temp;
        reverse_string_recursive(str, n - 1);
    }
}

void reverse_string_iterative(char* str, int n) {
    char temp;
    for (int i = 0; i < n / 2; i++) {
        temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}