//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to count the number of words in a string
int wordCount(char *str) {
    int count = 0;
    int inWord = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == ' ' || str[i] == '\n' || str[i] == '\t') {
            inWord = 0;
        } else if (!inWord) {
            inWord = 1;
            count++;
        }
    }
    return count;
}

// Function to reverse a string
void reverseString(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Function to convert a string to lowercase
void toLower(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            str[i] += 32;
        }
    }
}

// Function to convert a string to uppercase
void toUpper(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        if (str[i] >= 'a' && str[i] <= 'z') {
            str[i] -= 32;
        }
    }
}

// Function to remove all spaces from a string
void removeSpaces(char *str) {
    int len = strlen(str);
    int newLen = 0;
    for (int i = 0; i < len; i++) {
        if (str[i] != ' ' && str[i] != '\n' && str[i] != '\t') {
            str[newLen++] = str[i];
        }
    }
    str[newLen] = '\0';
}

// Function to print a histogram of the characters in a string
void printHistogram(char *str) {
    int len = strlen(str);
    int counts[256] = {0};
    for (int i = 0; i < len; i++) {
        counts[str[i]]++;
    }
    for (int i = 0; i < 256; i++) {
        if (counts[i] > 0) {
            printf("%c: %d\n", i, counts[i]);
        }
    }
}

int main() {
    char str[] = "Hello, world!";

    printf("Original string: %s\n", str);
    printf("Number of words: %d\n", wordCount(str));
    reverseString(str);
    printf("Reversed string: %s\n", str);
    toLower(str);
    printf("Lowercase string: %s\n", str);
    toUpper(str);
    printf("Uppercase string: %s\n", str);
    removeSpaces(str);
    printf("String without spaces: %s\n", str);
    printHistogram(str);
    return 0;
}