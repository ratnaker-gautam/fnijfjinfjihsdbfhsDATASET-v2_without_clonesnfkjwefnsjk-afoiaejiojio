//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STRING_LENGTH 1024
#define NUM_OF_STRINGS 10
#define MIN_LENGTH 20
#define MAX_LENGTH 100

void generateRandomStrings(char *strings[], int numOfStrings);
void printInstruction();
int main() {
    char *strings[NUM_OF_STRINGS];
    generateRandomStrings(strings, NUM_OF_STRINGS);

    clock_t start = clock();
    int i;

    printInstruction();

    for (i = 0; i < NUM_OF_STRINGS; i++) {
        printf("Type the following string as fast as you can: \n");
        printf("%s\n", strings[i]);
        scanf("%s", strings[i]);
        if (strcmp(strings[i], strings[i]) != 0) {
            printf("Error! Please type the string exactly as it appears.\n");
            i--;
        }
    }

    clock_t end = clock();
    double elapsed_seconds = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Congratulations! You have completed the typing speed test in %f seconds!", elapsed_seconds);

    return 0;
}

void generateRandomStrings(char *strings[], int numOfStrings) {
    int i;
    for (i = 0; i < numOfStrings; i++) {
        strings[i] = malloc(sizeof(char) * (rand() % (MAX_LENGTH - MIN_LENGTH + 1) + MIN_LENGTH));
        int j;
        for (j = 0; j < rand() % (MAX_LENGTH - MIN_LENGTH + 1) + MIN_LENGTH; j++) {
            strings[i][j] = rand() % 26 + 'A';
            if (rand() % 2 == 0) strings[i][j] = rand() % 10 + '0';
            else if (rand() % 5 == 0) strings[i][j] = '_';
            else if (rand() % 3 == 0) strings[i][j] = ' ';
        }
        strings[i][rand() % (MAX_LENGTH - MIN_LENGTH + 1) + MIN_LENGTH] = '\0';
    }
}

void printInstruction() {
    printf("\n*** Welcome to the Exciting C Typing Speed Test! ***\n");
    printf("Get ready to put your fingers to the test!\n");
    printf("Type each of the following randomly generated strings as fast as you can!\n");
    printf("Press Enter after each string to proceed to the next one!\n");
    printf("Error messages will appear if you type incorrectly.\n");
    printf("May the force be with you!\n");
}