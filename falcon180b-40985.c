//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 10
#define MAX_WORD_LENGTH 20

char words[MAX_WORDS][MAX_WORD_LENGTH] = {
    "apple",
    "banana",
    "cherry",
    "date",
    "elderberry",
    "fig",
    "grape",
    "honeydew",
    "kiwi",
    "lemon"
};

int main() {
    int i, j, correctWords = 0;
    char input[MAX_WORD_LENGTH];
    int inputLength;
    int totalWords = 0;
    int elapsedTime;
    double wordsPerMinute;

    srand(time(NULL));

    for (i = 0; i < MAX_WORDS; i++) {
        int wordLength = rand() % MAX_WORD_LENGTH;
        strncpy(words[i], words[i], wordLength);
        words[i][wordLength] = '\0';
    }

    printf("Welcome to the Typing Speed Test!\n");
    printf("You will have 1 minute to type as many words as possible.\n");
    printf("Press enter to begin.\n");
    scanf("%s", input);

    elapsedTime = time(NULL);

    while (elapsedTime - time(NULL) < 60) {
        printf("%s", words[totalWords]);
        totalWords++;
        if (totalWords == MAX_WORDS) {
            totalWords = 0;
        }

        inputLength = 0;
        while ((inputLength < MAX_WORD_LENGTH) && (input[inputLength]!= '\n')) {
            if (input[inputLength] == words[totalWords][inputLength]) {
                correctWords++;
            }
            inputLength++;
        }

        if (input[inputLength] == '\n') {
            input[inputLength] = '\0';
        }
    }

    wordsPerMinute = (double)correctWords / (60.0 - (time(NULL) - elapsedTime));

    printf("\nTime's up! You typed %d words correctly.\n", correctWords);
    printf("Your typing speed is %.2f words per minute.\n", wordsPerMinute);

    return 0;
}