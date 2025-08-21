//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LENGTH 1024
#define MIN_LENGTH 10

// Function to calculate the complexity of a sentence
int calculate_complexity(char *sentence) {
    int length = strlen(sentence);
    int complexity = 0;

    // Check for the presence of special characters
    if (strchr(sentence, '!') || strchr(sentence, '@') || strchr(sentence, '#')) {
        complexity++;
    }

    // Check for the presence of digits
    if (strchr(sentence, '0') || strchr(sentence, '1') || strchr(sentence, '2') || strchr(sentence, '3') || strchr(sentence, '4') || strchr(sentence, '5') || strchr(sentence, '6') || strchr(sentence, '7') || strchr(sentence, '8') || strchr(sentence, '9')) {
        complexity++;
    }

    // Check for the presence of uppercase letters
    if (strchr(sentence, 'A') || strchr(sentence, 'B') || strchr(sentence, 'C') || strchr(sentence, 'D') || strchr(sentence, 'E') || strchr(sentence, 'F')) {
        complexity++;
    }

    // Calculate the complexity based on the length of the sentence
    complexity += length;

    return complexity;
}

int main() {
    char sentence[MAX_LENGTH];
    int complexity;

    // Read a sentence from the user
    printf("Enter a sentence: ");
    fgets(sentence, MAX_LENGTH, stdin);

    // Calculate the complexity of the sentence
    complexity = calculate_complexity(sentence);

    // Print the complexity of the sentence
    printf("The complexity of the sentence is %d\n", complexity);

    return 0;
}