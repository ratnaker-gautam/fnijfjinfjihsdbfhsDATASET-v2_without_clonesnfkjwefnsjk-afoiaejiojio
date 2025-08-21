//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MIN_LENGTH 20
#define MAX_LENGTH 100
#define NUM_STRINGS 10

void generateRandomString(char *str, int length) {
    for (int i = 0; i < length; i++) {
        str[i] = 'a' + (rand() % 26);
    }
    str[length] = '\0';
}

void printString(char *str) {
    for (int i = 0; i < strlen(str); i++) {
        printf("%c", str[i]);
        fflush(stdout);
        usleep(50000); // Delay between characters for fairness
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    char strings[NUM_STRINGS][MAX_LENGTH];

    for (int i = 0; i < NUM_STRINGS; i++) {
        int length = rand() % (MAX_LENGTH - MIN_LENGTH + 1) + MIN_LENGTH;
        generateRandomString(strings[i], length);
        printf("String %d: %s\n", i + 1, strings[i]);
    }

    clock_t start = clock();

    for (int i = 0; i < NUM_STRINGS; i++) {
        printString(strings[i]);
        scanf("%s", strings[i]);
    }

    clock_t end = clock();

    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Total time spent: %.2f seconds\n", time_spent);

    return 0;
}