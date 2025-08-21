//Falcon2-11B DATASET v1.0 Category: Typing Speed Test ; Style: creative
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define NUM_TESTS 100

void print_results(int* results, int num_tests) {
    int max = 0;
    int min = 100;

    for (int i = 0; i < num_tests; i++) {
        if (results[i] > max)
            max = results[i];
        if (results[i] < min)
            min = results[i];
    }

    printf("Max speed: %d words per minute\n", (int)((float)max / 5.0));
    printf("Min speed: %d words per minute\n", (int)((float)min / 5.0));
}

int main() {
    int results[NUM_TESTS];
    for (int i = 0; i < NUM_TESTS; i++) {
        results[i] = 0;
    }

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    for (int i = 0; i < NUM_TESTS; i++) {
        char sentence[100] = "This is a sentence to type";
        int words = strlen(sentence);
        int letters = words * 5;
        int words_typed = 0;

        while (words_typed < words) {
            int c = getchar();
            if (c == '\n') {
                words_typed += 5;
            } else {
                words_typed++;
            }
        }

        results[i] = words_typed / 5;
    }

    clock_gettime(CLOCK_MONOTONIC, &end);
    double duration = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1000000000.0;

    printf("Typing speed test complete\n");
    printf("Time taken: %.3lf seconds\n", duration);
    print_results(results, NUM_TESTS);

    return 0;
}