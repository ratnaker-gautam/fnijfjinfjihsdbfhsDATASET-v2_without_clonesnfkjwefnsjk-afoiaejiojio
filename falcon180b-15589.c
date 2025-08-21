//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
    int correct;
    int incorrect;
} Word;

void loadWords(Word words[], int numWords) {
    FILE *file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error loading words file\n");
        exit(1);
    }

    int i = 0;
    while (i < numWords && fscanf(file, "%s", words[i].word)!= EOF) {
        words[i].length = strlen(words[i].word);
        i++;
    }

    fclose(file);
}

int isCorrect(const char *word, int length) {
    return (length == strlen(word) && strcasecmp(word, "") == 0);
}

void displayStatistics(int numWords, Word words[]) {
    int correct = 0;
    int incorrect = 0;

    for (int i = 0; i < numWords; i++) {
        if (isCorrect(words[i].word, words[i].length)) {
            correct++;
        } else {
            incorrect++;
        }
    }

    printf("Correct: %d\n", correct);
    printf("Incorrect: %d\n", incorrect);
    printf("Accuracy: %.2f%%\n", (100.0 * correct) / numWords);
}

int main() {
    int numWords;
    printf("Enter the number of words: ");
    scanf("%d", &numWords);

    Word words[numWords];
    loadWords(words, numWords);

    int correct = 0;
    int incorrect = 0;

    time_t startTime = time(NULL);
    int elapsedTime = 0;

    while (elapsedTime < 60) {
        for (int i = 0; i < numWords; i++) {
            printf("Type %s: ", words[i].word);
            char input[MAX_WORD_LENGTH];
            fgets(input, MAX_WORD_LENGTH, stdin);
            input[strcspn(input, "\n")] = '\0';

            if (isCorrect(input, strlen(input))) {
                correct++;
            } else {
                incorrect++;
            }
        }

        elapsedTime = time(NULL) - startTime;
    }

    displayStatistics(numWords, words);

    return 0;
}