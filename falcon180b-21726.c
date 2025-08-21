//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define WORD_LENGTH 10

struct Word {
    char word[WORD_LENGTH];
    int length;
};

struct Word words[MAX_WORDS];

void generateWords() {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        struct Word* word = &words[i];
        word->length = rand() % (WORD_LENGTH + 1);
        int j;
        for (j = 0; j < word->length; j++) {
            word->word[j] = rand() % 26 + 'a';
        }
        word->word[word->length] = '\0';
    }
}

int main() {
    srand(time(NULL));
    generateWords();

    int totalWords = 0;
    int correctWords = 0;
    int wrongWords = 0;
    int totalLetters = 0;
    int correctLetters = 0;
    int wrongLetters = 0;
    int speed = 0;
    int accuracy = 0;

    printf("C Typing Speed Test\n\n");
    printf("Press enter to start...\n");
    getchar();

    int startTime = clock();

    while (totalWords < MAX_WORDS) {
        struct Word* word = &words[totalWords];
        printf("Type the word: %s\n", word->word);
        char input[WORD_LENGTH];
        scanf("%s", input);

        int j;
        for (j = 0; j < strlen(input); j++) {
            if (input[j] == word->word[j]) {
                correctLetters++;
            } else {
                wrongLetters++;
            }
        }

        if (strlen(input) == word->length && strcmp(input, word->word) == 0) {
            correctWords++;
        } else {
            wrongWords++;
        }

        totalWords++;
        totalLetters += strlen(input);
        if (difftime(clock(), startTime) >= 60) {
            speed = totalWords / (difftime(clock(), startTime) / 60);
            accuracy = (correctWords * 100) / totalWords;
            break;
        }
    }

    printf("\nResults:\n");
    printf("Total Words: %d\n", totalWords);
    printf("Correct Words: %d\n", correctWords);
    printf("Wrong Words: %d\n", wrongWords);
    printf("Total Letters: %d\n", totalLetters);
    printf("Correct Letters: %d\n", correctLetters);
    printf("Wrong Letters: %d\n", wrongLetters);
    printf("Speed (WPM): %d\n", speed);
    printf("Accuracy: %d%%\n", accuracy);

    return 0;
}