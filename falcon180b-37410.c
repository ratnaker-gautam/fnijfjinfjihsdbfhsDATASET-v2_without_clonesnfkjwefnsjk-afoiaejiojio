//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100

// Function to count words in a string
int countWords(char* str) {
    int count = 0;
    char* word = strtok(str, " \t\n\r\f\v,.?!:;\"'");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " \t\n\r\f\v,.?!:;\"'");
    }
    return count;
}

// Function to print words in a string
void printWords(char* str) {
    char* word = strtok(str, " \t\n\r\f\v,.?!:;\"'");
    while (word!= NULL) {
        printf("%s ", word);
        word = strtok(NULL, " \t\n\r\f\v,.?!:;\"'");
    }
}

int main() {
    FILE* fp;
    char ch;
    char str[MAX_WORD_LENGTH];
    int count = 0;

    // Open file for reading
    fp = fopen("input.txt", "r");

    // Check if file was opened successfully
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read file character by character
    while ((ch = fgetc(fp))!= EOF) {
        // Check if character is a letter
        if (isalpha(ch)) {
            // Add character to string
            str[count] = ch;
            count++;
        } else if (count > 0) {
            // If string is not empty, reset count and print word
            str[count] = '\0';
            count = 0;
            printWords(str);
        }
    }

    // Print last word
    str[count] = '\0';
    printWords(str);

    // Close file
    fclose(fp);

    return 0;
}