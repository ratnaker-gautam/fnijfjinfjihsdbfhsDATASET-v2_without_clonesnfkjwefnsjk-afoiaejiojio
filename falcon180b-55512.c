//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to reverse a string
void reverseString(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to count words in a string
int countWords(char *str) {
    int count = 0;
    char *ptr = strtok(str, " ");

    while (ptr!= NULL) {
        count++;
        ptr = strtok(NULL, " ");
    }

    return count;
}

// Function to count characters in a string
int countChars(char *str) {
    int count = 0;

    while (*str) {
        count++;
        str++;
    }

    return count;
}

// Function to count lines in a string
int countLines(char *str) {
    int count = 0;
    char *ptr = str;

    while (*ptr) {
        if (*ptr == '\n') {
            count++;
        }
        ptr++;
    }

    return count;
}

// Function to display statistics of a string
void displayStats(char *str) {
    int words = countWords(str);
    int chars = countChars(str);
    int lines = countLines(str);

    printf("Number of words: %d\n", words);
    printf("Number of characters: %d\n", chars);
    printf("Number of lines: %d\n", lines);
}

int main() {
    char str[1000];
    printf("Enter a string: ");
    fgets(str, 1000, stdin);
    reverseString(str);
    displayStats(str);

    return 0;
}