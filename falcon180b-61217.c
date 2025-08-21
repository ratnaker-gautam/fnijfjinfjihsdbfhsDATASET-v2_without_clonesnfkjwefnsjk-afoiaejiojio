//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 50
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

Word words[MAX_WORDS];

void initWords() {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].length = rand() % (MAX_WORD_LENGTH - 3) + 3;
        words[i].word[0] = (char) ('a' + rand() % 26);
        int j;
        for (j = 1; j < words[i].length; j++) {
            words[i].word[j] = (char) ('a' + rand() % 26);
        }
        words[i].word[words[i].length] = '\0';
    }
}

int main() {
    srand(time(NULL));
    initWords();

    int correct = 0, incorrect = 0;
    int totalWords = 0;

    printf("Welcome to the Typing Speed Test!\n");
    printf("You will be presented with words to type.\n");
    printf("Type as many words as you can in 60 seconds.\n");
    printf("Press enter to begin:\n");
    getchar();

    clock_t start = clock();
    while (clock() - start < 60 * CLOCKS_PER_SEC) {
        int index = rand() % MAX_WORDS;
        Word word = words[index];
        char* wordToType = word.word;

        printf("%s\n", wordToType);

        char input[MAX_WORD_LENGTH];
        scanf("%s", input);

        if (strcmp(input, wordToType) == 0) {
            correct++;
        } else {
            incorrect++;
        }

        totalWords++;
    }

    clock_t end = clock();
    double elapsedTime = (double) (end - start) / CLOCKS_PER_SEC;

    printf("\nTest complete!\n");
    printf("You typed %d words in %.2f seconds.\n", totalWords, elapsedTime);
    printf("Correct: %d\n", correct);
    printf("Incorrect: %d\n", incorrect);

    return 0;
}