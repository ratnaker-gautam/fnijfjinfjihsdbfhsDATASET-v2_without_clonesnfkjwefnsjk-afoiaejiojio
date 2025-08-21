//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    char *words[] = {"The", "quick", "brown", "fox", "jumps", "over", "the", "lazy", "dog."};
    int numWords = sizeof(words)/sizeof(char *);

    srand(time(NULL));
    int wordIndex = rand() % numWords;

    printf("Type the following sentence:\n");
    for (int i = 0; i < numWords; i++) {
        if (i == wordIndex) {
            printf("%s ", words[i]);
        } else {
            printf("%s ", words[i]);
        }
    }

    int wordsTyped = 0;
    int lettersTyped = 0;
    int correctLetters = 0;
    int wrongLetters = 0;

    char input[100];
    while (1) {
        fgets(input, 100, stdin);
        input[strcspn(input, "\n")] = '\0';

        for (int i = 0; i < strlen(input); i++) {
            if (i < strlen(words[wordIndex])) {
                if (input[i] == words[wordIndex][i]) {
                    correctLetters++;
                } else {
                    wrongLetters++;
                }
            } else {
                break;
            }
        }

        if (strlen(input) >= strlen(words[wordIndex])) {
            wordsTyped++;
            lettersTyped += strlen(words[wordIndex]);
            printf("\nCorrect!\n");
        } else {
            printf("\nIncorrect.\n");
        }

        if (wordsTyped == numWords) {
            break;
        }

        wordIndex = rand() % numWords;
        printf("Type the following sentence:\n");
        for (int i = 0; i < numWords; i++) {
            if (i == wordIndex) {
                printf("%s ", words[i]);
            } else {
                printf("%s ", words[i]);
            }
        }
    }

    printf("\nYou typed %d words correctly out of %d.\n", wordsTyped, numWords);
    printf("You typed %d letters correctly out of %d.\n", correctLetters, lettersTyped);
    printf("You typed %d letters incorrectly.\n", wrongLetters);

    return 0;
}