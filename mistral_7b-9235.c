//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_STR_LEN 100
#define NUM_STRINGS 10
#define MIN_LENGTH 15
#define MAX_LENGTH 50

typedef struct {
    char str[MAX_STR_LEN];
    int length;
} StringStruct;

void generateStrings(StringStruct strings[NUM_STRINGS]);
void printString(StringStruct str);
void printTimer(clock_t start, clock_t end);

int main() {
    StringStruct strings[NUM_STRINGS];
    clock_t start, end;

    generateStrings(strings);

    printf("\n***** Ada Lovelace's Dreaming Machine *****\n\n");

    for (int i = 0; i < NUM_STRINGS; ++i) {
        start = clock();
        printString(strings[i]);
        end = clock();
        printTimer(start, end);
    }

    return 0;
}

void generateStrings(StringStruct strings[NUM_STRINGS]) {
    for (int i = 0; i < NUM_STRINGS; ++i) {
        strings[i].length = rand() % (MAX_LENGTH - MIN_LENGTH + 1) + MIN_LENGTH;
        for (int j = 0; j < strings[i].length; ++j) {
            strings[i].str[j] = 'A' + (rand() % 26);
        }
        strings[i].str[strings[i].length] = '\0';
    }
}

void printString(StringStruct str) {
    printf("\n%s", str.str);
}

void printTimer(clock_t start, clock_t end) {
    double seconds = (end - start) / CLOCKS_PER_SEC;
    printf(" - Time Elapsed: %f seconds\n", seconds);
}