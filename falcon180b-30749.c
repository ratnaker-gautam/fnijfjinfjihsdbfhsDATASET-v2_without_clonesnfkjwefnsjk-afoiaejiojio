//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: lively
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MIN_WORD_LENGTH 3
#define MAX_WORD_LENGTH 30

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void loadWords(char* filename, WordCount* wordCounts) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error loading words file.\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char* word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            int length = strlen(word);
            if (length >= MIN_WORD_LENGTH && length <= MAX_WORD_LENGTH) {
                WordCount* count = wordCounts;
                while (count->count!= 0) {
                    count++;
                }
                if (count - wordCounts >= MAX_WORDS) {
                    printf("Error: too many words.\n");
                    exit(1);
                }
                strcpy(count->word, word);
                count->count = 1;
            }
            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(file);
}

int isSpam(char* email, WordCount* wordCounts) {
    int spamCount = 0;
    char* word = strtok(email, " \t\n\r\f\v");
    while (word!= NULL) {
        int length = strlen(word);
        if (length >= MIN_WORD_LENGTH && length <= MAX_WORD_LENGTH) {
            WordCount* count = wordCounts;
            while (count->count!= 0) {
                if (strcmp(count->word, word) == 0) {
                    spamCount++;
                }
                count++;
            }
        }
        word = strtok(NULL, " \t\n\r\f\v");
    }

    if (spamCount >= 3) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    WordCount wordCounts[MAX_WORDS];
    loadWords("words.txt", wordCounts);

    char email[1000];
    printf("Enter email: ");
    fgets(email, 1000, stdin);

    if (isSpam(email, wordCounts)) {
        printf("Spam detected.\n");
    } else {
        printf("No spam detected.\n");
    }

    return 0;
}