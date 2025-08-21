//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 10
#define WORD_LENGTH 10

char words[MAX_WORDS][WORD_LENGTH] = {
    "romeo",
    "juliet",
    "love",
    "star",
    "crossed",
    "fair",
    "death",
    "night",
    "day",
    "rose"
};

int main() {
    srand(time(NULL));
    int wordIndex = rand() % MAX_WORDS;
    char *word = words[wordIndex];

    printf("Enter the following word: ");
    for (int i = 0; i < strlen(word); i++) {
        printf("_");
    }
    printf("\n");

    int correctLetters = 0;
    int incorrectLetters = 0;
    int totalLetters = strlen(word);

    char letter;
    while ((letter = getchar())!= '\n') {
        if (isalpha(letter)) {
            if (tolower(letter) == tolower(word[correctLetters])) {
                correctLetters++;
            } else {
                incorrectLetters++;
            }
        }
    }

    if (correctLetters == totalLetters) {
        printf("You have successfully typed \"%s\"!\n", word);
    } else {
        printf("Sorry, you did not type \"%s\" correctly.\n", word);
    }

    return 0;
}