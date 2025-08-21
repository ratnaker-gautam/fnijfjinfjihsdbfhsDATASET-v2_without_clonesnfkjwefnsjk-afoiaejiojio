//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 100
#define WORD_LENGTH_MIN 4
#define WORD_LENGTH_MAX 10
#define TIME_LIMIT 60

typedef struct {
    char word[WORD_LENGTH_MAX + 1];
    int length;
} Word;

Word words[MAX_WORDS];
int numWords = 0;

void loadWords(char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error loading words file.\n");
        exit(1);
    }

    char line[100];
    while (fgets(line, sizeof(line), file)!= NULL && numWords < MAX_WORDS) {
        int length = strlen(line);
        if (length >= WORD_LENGTH_MIN && length <= WORD_LENGTH_MAX) {
            strcpy(words[numWords].word, line);
            words[numWords].length = length;
            numWords++;
        }
    }

    fclose(file);
}

void printWords() {
    for (int i = 0; i < numWords; i++) {
        printf("%s (%d characters)\n", words[i].word, words[i].length);
    }
}

void test(int timeLimit) {
    int score = 0;
    int incorrect = 0;
    int timeLeft = timeLimit;

    printf("Type as many words as you can in %d seconds.\n", timeLimit);

    char input[WORD_LENGTH_MAX + 1];
    for (int i = 0; i < numWords; i++) {
        printf("%s: ", words[i].word);
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';

        int inputLength = strlen(input);
        if (inputLength == words[i].length && strcmp(input, words[i].word) == 0) {
            score++;
        } else {
            incorrect++;
        }

        timeLeft--;
        if (timeLeft == 0) {
            break;
        }
    }

    printf("\nTest complete.\n");
    printf("Score: %d\n", score);
    printf("Incorrect: %d\n", incorrect);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <words_file>\n", argv[0]);
        return 1;
    }

    loadWords(argv[1]);
    printWords();

    int timeLimit = TIME_LIMIT;
    test(timeLimit);

    return 0;
}