//Falcon2-11B DATASET v1.0 Category: Word Count Tool ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int countChars(char *str, char c) {
    int count = 0;
    while (*str!= '\0') {
        if (*str == c) {
            count++;
        }
        str++;
    }
    return count;
}

int main() {
    char input[100];
    printf("Enter a string: ");
    fgets(input, sizeof(input), stdin);

    int numChars = strlen(input);
    printf("Number of characters in the string: %d\n", numChars);

    int numWords = 0;
    int numSentences = 0;

    char *word = strtok(input, " \n");
    while (word!= NULL) {
        numWords++;
        word = strtok(NULL, " \n");
    }

    char *sentence = strtok(input, ".");
    while (sentence!= NULL) {
        numSentences++;
        sentence = strtok(NULL, ".");
    }

    printf("Number of words in the string: %d\n", numWords);
    printf("Number of sentences in the string: %d\n", numSentences);

    int numDigits = 0;
    int numLetters = 0;
    int numUpperCase = 0;
    int numLowerCase = 0;

    for (int i = 0; input[i]!= '\0'; i++) {
        if (input[i] >= 48 && input[i] <= 57) {
            numDigits++;
        } else if (input[i] >= 65 && input[i] <= 90) {
            numUpperCase++;
        } else if (input[i] >= 97 && input[i] <= 122) {
            numLowerCase++;
        } else {
            numLetters++;
        }
    }

    printf("Number of digits in the string: %d\n", numDigits);
    printf("Number of letters in the string: %d\n", numLetters);
    printf("Number of uppercase letters in the string: %d\n", numUpperCase);
    printf("Number of lowercase letters in the string: %d\n", numLowerCase);

    return 0;
}