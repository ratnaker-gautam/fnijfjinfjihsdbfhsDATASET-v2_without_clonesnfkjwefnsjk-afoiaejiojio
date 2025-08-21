//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 10
#define MAX_TEST_DURATION 60

typedef struct {
    char word[MAX_WORD_LENGTH + 1];
    int length;
} Word;

void loadWords(Word words[], int numWords) {
    FILE *file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    int count = 0;
    while (count < numWords && fscanf(file, "%s", words[count].word)!= EOF) {
        words[count].length = strlen(words[count].word);
        count++;
    }

    fclose(file);
}

void startTimer(int duration) {
    time_t startTime = time(NULL);
    time_t endTime = startTime + duration;

    while (difftime(time(NULL), startTime) < duration) {
        printf("\r%d seconds remaining", (int)difftime(endTime, time(NULL)));
        fflush(stdout);
        usleep(100000);
    }

    printf("\nTime's up!\n");
}

int main() {
    srand(time(NULL));

    int numWords;
    printf("Enter the number of words to type (1-1000): ");
    scanf("%d", &numWords);

    Word words[numWords];
    loadWords(words, numWords);

    int numTests = 5;
    int numCorrect = 0;

    for (int i = 0; i < numTests; i++) {
        int wordIndex = rand() % numWords;
        printf("Test %d: Type the word \"%s\"\n", i + 1, words[wordIndex].word);

        char input[MAX_WORD_LENGTH + 1];
        fgets(input, MAX_WORD_LENGTH + 1, stdin);

        input[strcspn(input, "\n")] = '\0'; // Remove newline character

        if (strcmp(input, words[wordIndex].word) == 0) {
            printf("Correct!\n");
            numCorrect++;
        } else {
            printf("Incorrect.\n");
        }
    }

    int totalWords = numWords * numTests;
    int wordsPerMinute = totalWords / (MAX_TEST_DURATION / 60);

    printf("\nResults:\n");
    printf("Total words typed: %d\n", totalWords);
    printf("Words per minute: %d\n", wordsPerMinute);
    printf("Accuracy: %d%%\n", (int)(100.0 * numCorrect / numWords / numTests));

    return 0;
}