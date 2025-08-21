//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

Word words[MAX_WORDS];
int numWords;

void loadWords() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    Word word;

    file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error loading words.\n");
        exit(1);
    }

    numWords = 0;
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Too many words in file.\n");
            exit(1);
        }

        word.length = strlen(line);
        if (word.length > MAX_WORD_LENGTH) {
            printf("Word is too long.\n");
            exit(1);
        }

        strcpy(word.word, line);
        words[numWords++] = word;
    }

    fclose(file);
}

void printWords() {
    int i;

    for (i = 0; i < numWords; i++) {
        printf("%s\n", words[i].word);
    }
}

int main() {
    loadWords();
    printWords();

    int i;
    for (i = 0; i < numWords; i++) {
        printf("Enter %s: ", words[i].word);
        char input[MAX_WORD_LENGTH];
        fgets(input, MAX_WORD_LENGTH, stdin);

        int j;
        for (j = 0; j < strlen(input); j++) {
            if (!isalpha(input[j])) {
                printf("Invalid input.\n");
                return 1;
            }
        }

        int correct = 0;
        int incorrect = 0;

        int k;
        for (k = 0; k < strlen(words[i].word); k++) {
            if (tolower(input[k]) == tolower(words[i].word[k])) {
                correct++;
            } else {
                incorrect++;
            }
        }

        if (incorrect == 0) {
            printf("Correct!\n");
        } else {
            printf("Incorrect. You missed %d letters.\n", incorrect);
        }

        printf("Your score is %d out of %d.\n\n", correct, words[i].length);
    }

    return 0;
}