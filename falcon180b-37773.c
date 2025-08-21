//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

// Function to count the number of words in a string
int countWords(char* str) {
    int count = 0;
    char* word = strtok(str, " ");

    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }

    return count;
}

// Function to calculate the length of the longest word in a string
int longestWordLength(char* str) {
    int maxLength = 0;
    char* word = strtok(str, " ");

    while (word!= NULL) {
        int length = strlen(word);

        if (length > maxLength) {
            maxLength = length;
        }

        word = strtok(NULL, " ");
    }

    return maxLength;
}

// Function to calculate the average word length in a string
double averageWordLength(char* str) {
    int totalLength = 0;
    char* word = strtok(str, " ");

    while (word!= NULL) {
        totalLength += strlen(word);
        word = strtok(NULL, " ");
    }

    return (double)totalLength / countWords(str);
}

// Function to print the fitness statistics for a string
void printFitnessStats(char* str) {
    int numWords = countWords(str);
    int maxWordLength = longestWordLength(str);
    double avgWordLength = averageWordLength(str);

    printf("Number of words: %d\n", numWords);
    printf("Longest word length: %d\n", maxWordLength);
    printf("Average word length: %.2f\n", avgWordLength);
}

int main() {
    char input[MAX_SIZE];

    // Prompt the user to enter a string
    printf("Enter a string to analyze its fitness: ");
    fgets(input, MAX_SIZE, stdin);

    // Remove the newline character at the end of the input string
    input[strcspn(input, "\n")] = '\0';

    // Print the fitness statistics for the input string
    printFitnessStats(input);

    return 0;
}