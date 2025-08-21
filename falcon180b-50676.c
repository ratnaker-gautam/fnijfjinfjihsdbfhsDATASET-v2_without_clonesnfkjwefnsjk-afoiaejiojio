//Falcon-180B DATASET v1.0 Category: Text processing ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *file;
    char filename[100];
    char buffer[1000];
    char *token;
    int i = 0;
    time_t start, end;

    printf("Enter filename: ");
    scanf("%s", filename);

    file = fopen(filename, "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    WordCount words[MAX_WORDS];
    memset(words, 0, sizeof(words));

    while (fgets(buffer, sizeof(buffer), file)!= NULL) {
        token = strtok(buffer, ",.!?;:\"'");

        while (token!= NULL) {
            if (i >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            }

            strcpy(words[i].word, token);
            words[i].count++;
            i++;

            token = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(file);

    qsort(words, i, sizeof(WordCount), compareWords);

    printf("Top 10 most frequent words:\n");

    for (int j = 0; j < 10 && j < i; j++) {
        printf("%-20s %d\n", words[j].word, words[j].count);
    }

    return 0;
}