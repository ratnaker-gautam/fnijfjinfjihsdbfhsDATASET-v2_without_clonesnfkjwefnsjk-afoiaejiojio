//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 10000

void generateString(char *str) {
    int i;
    for (i = 0; i < SIZE; i++) {
        str[i] = 'A' + (rand() % 26);
    }
    str[SIZE] = '\0';
}

void printString(char *str) {
    int i;
    for (i = 0; i < SIZE; i++) {
        printf("%c", str[i]);
    }
    printf("\n");
}

int main(void) {
    char str1[SIZE], str2[SIZE], str3[SIZE];
    int i, j, len1, len2, start, end, elapsed;

    srand(time(NULL));

    generateString(str1);
    generateString(str2);

    printf("String 1: ");
    fflush(stdout);
    start = clock();
    printString(str1);
    end = clock();
    elapsed = (end - start);
    printf("Time elapsed: %d milliseconds\n", elapsed);

    strcpy(str3, str1);
    strncpy(str2, str1, SIZE);

    printf("String 2 (strncpy): ");
    fflush(stdout);
    start = clock();
    printString(str2);
    end = clock();
    elapsed = (end - start);
    printf("Time elapsed: %d milliseconds\n", elapsed);

    printf("String 3 (strcpy): ");
    fflush(stdout);
    start = clock();
    printString(str3);
    end = clock();
    elapsed = (end - start);
    printf("Time elapsed: %d milliseconds\n", elapsed);

    for (i = 0; i < SIZE; i++) {
        if (str1[i] != str2[i]) {
            printf("Strings differ at index %d\n", i);
            break;
        }
    }

    if (i == SIZE) {
        printf("Strings are identical\n");
    }

    return 0;
}