//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LENGTH 100
#define NUM_CHARS 26

int main() {
    char input[MAX_LENGTH];
    char random_string[MAX_LENGTH];
    clock_t start, end;
    double elapsed_time;
    int random_indexes[MAX_LENGTH];
    char chars[NUM_CHARS];

    memset(chars, 0, NUM_CHARS * sizeof(char));
    memset(random_string, 0, MAX_LENGTH * sizeof(char));
    memset(input, 0, MAX_LENGTH * sizeof(char));

    for (int i = 0; i < NUM_CHARS; i++) {
        chars[i] = 'a' + i;
    }

    srand(time(NULL));

    for (int i = 0; i < MAX_LENGTH; i++) {
        random_indexes[i] = rand() % NUM_CHARS;
        random_string[i] = chars[random_indexes[i]];
    }

    printf("Type the following random string as fast as you can:\n");
    printf("%s\n", random_string);

    start = clock();

    fgets(input, sizeof(input), stdin);
    strtok(input, "\n");

    end = clock();

    elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Time taken: %.6f seconds\n", elapsed_time);

    int correct_chars = 0;

    for (int i = 0; i < MAX_LENGTH; i++) {
        if (input[i] == random_string[i]) {
            correct_chars++;
        }
    }

    printf("Number of correct characters: %d\n", correct_chars);

    return 0;
}