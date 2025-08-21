//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 512
#define NUM_STRINGS 100

typedef struct {
    char str[SIZE];
    int length;
} String;

void generateStrings(String strings[], int numStrings);
void printStrings(String strings[], int numStrings);
void testTypingSpeed(String strings[], int numStrings, int *errors, int *wpm);

int main() {
    String strings[NUM_STRINGS];
    int errors = 0, wpm;

    srand(time(NULL));
    generateStrings(strings, NUM_STRINGS);

    clock_t start = clock();
    testTypingSpeed(strings, NUM_STRINGS, &errors, &wpm);
    clock_t end = clock();

    printf("Errors: %d\n", errors);
    printf("Words Per Minute: %d\n", wpm);
    printf("Time Taken: %f seconds\n", (float)(end - start) / CLOCKS_PER_SEC);

    return 0;
}

void generateStrings(String strings[], int numStrings) {
    for (int i = 0; i < numStrings; i++) {
        strcpy(strings[i].str, "");

        int length = rand() % 50 + 10;
        strings[i].length = length;

        for (int j = 0; j < length; j++) {
            strings[i].str[j] = 'a' + (rand() % 26);
        }
        strings[i].str[length] = '\0';
    }
}

void printStrings(String strings[], int numStrings) {
    for (int i = 0; i < numStrings; i++) {
        printf("String %d: %s\n", i, strings[i].str);
    }
}

void testTypingSpeed(String strings[], int numStrings, int *errors, int *wpm) {
    *errors = 0;
    *wpm = 0;

    const char *expected = "";

    for (int i = 0; i < numStrings; i++) {
        char input[SIZE];
        printf("Type the following string: %s\n", strings[i].str);
        scanf("%s", input);

        int comparisonLength = strlen(strings[i].str) > strlen(input) ? strlen(strings[i].str) : strlen(input);

        for (int j = 0; j < comparisonLength; j++) {
            if (strings[i].str[j] != input[j]) {
                printf("Error at position %d: Expected '%c', you typed '%c'.\n", j, strings[i].str[j], input[j]);
                (*errors)++;
                break;
            }
        }

        if (strlen(strings[i].str) == strlen(input)) {
            *wpm += 5;
        }
    }
}