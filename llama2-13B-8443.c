//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: random
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

#define MAX_STRING_LENGTH 1024

void randomize_string(char *str) {
    int i, j, random_char;

    for (i = 0; i < strlen(str); i++) {
        random_char = (rand() % 26) + 1; // 0-25, inclusive
        for (j = 0; j < i; j++) {
            if (str[j] == random_char) {
                // if the char already exists in the string, skip it
                continue;
            }
            str[i] = random_char;
            break;
        }
    }
}

int main() {
    char str[MAX_STRING_LENGTH];
    clock_t start, end;

    // generate a random string
    for (int i = 0; i < MAX_STRING_LENGTH; i++) {
        str[i] = 'a' + (rand() % 26);
    }

    // print the original string
    printf("Original string: %s\n", str);

    // randomize the string
    randomize_string(str);

    // print the randomized string
    printf("Randomized string: %s\n", str);

    // measure the time taken to randomize the string
    clock_t start_time = clock();
    randomize_string(str);
    clock_t end_time = clock();

    double time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    printf("Time taken to randomize string: %f seconds\n", time_taken);

    return 0;
}