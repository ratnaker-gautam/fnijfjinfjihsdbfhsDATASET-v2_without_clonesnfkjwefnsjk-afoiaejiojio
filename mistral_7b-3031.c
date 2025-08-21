//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define N 1000000
#define BUFFER_SIZE 1024

char *my_function(char *str) {
    int i;
    char *result = malloc(strlen(str) + 1);
    for (i = 0; str[i] != '\0'; i++) {
        result[i] = str[i] ^ 0x31; // XOR each character with 0x31 (Ascii '1')
    }
    result[i] = '\0';
    return result;
}

int main() {
    char str[N];
    char *result;
    double start_time, end_time;

    srand(time(NULL));
    printf("\n===============\n");
    printf(" Satisfied Benchmarking \n");
    printf("===============\n\n");

    for (int i = 0; i < 5; i++) {
        memset(str, rand() % 256, N);
        start_time = clock();
        result = my_function(str);
        end_time = clock();

        printf("Run %d:\n", i + 1);
        printf("Input: %s\n", str);
        printf("Output: %s\n", result);
        printf("Time taken: %lf microseconds\n", (end_time - start_time) / CLOCKS_PER_SEC * 1000000);
        free(result);
        memset(str, 0, N);
        usleep(rand() % 500000 + 200000); // Random sleep between runs
    }

    printf("\n===============\n");
    printf(" Benchmarking complete! \n");
    printf("===============\n");

    return 0;
}