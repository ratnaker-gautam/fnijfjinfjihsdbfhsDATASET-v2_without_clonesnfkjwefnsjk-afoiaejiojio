//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to count words in a sentence
int countWords(char* sentence) {
    int count = 0;
    int inWord = 0;
    for (int i = 0; i < strlen(sentence); i++) {
        if (isspace(sentence[i])) {
            inWord = 0;
        } else if (!inWord) {
            inWord = 1;
            count++;
        }
    }
    return count;
}

// Function to count words in a file
int countFileWords(FILE* file) {
    char ch;
    int count = 0;
    int inWord = 0;
    while ((ch = fgetc(file))!= EOF) {
        if (isspace(ch)) {
            inWord = 0;
        } else if (!inWord) {
            inWord = 1;
            count++;
        }
    }
    return count;
}

int main() {
    char sentence[1000];
    int count;

    // Example sentence
    strcpy(sentence, "The quick brown fox jumps over the lazy dog. ");

    // Count words in sentence
    count = countWords(sentence);
    printf("Number of words in sentence: %d\n", count);

    // Example file
    FILE* file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    // Count words in file
    count = countFileWords(file);
    printf("Number of words in file: %d\n", count);

    // Close file
    fclose(file);

    return 0;
}