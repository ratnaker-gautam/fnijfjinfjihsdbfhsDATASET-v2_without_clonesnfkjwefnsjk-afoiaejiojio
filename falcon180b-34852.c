//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

typedef struct {
    Word words[MAX_WORDS];
    int numWords;
} Index;

void createIndex(Index *index, FILE *file) {
    index->numWords = 0;
    
    Word tempWord;
    char ch;

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            strcpy(tempWord.word, "");
            int i = 0;

            while (isalpha(ch) && i < MAX_WORD_LENGTH - 1) {
                strcat(tempWord.word, ch);
                ch = fgetc(file);
            }

            tempWord.count = 1;
            strcpy(index->words[index->numWords].word, tempWord.word);
            index->numWords++;
        }
    }

    rewind(file);
}

void searchIndex(Index *index, char *query) {
    int i;

    for (i = 0; i < index->numWords; i++) {
        Word tempWord = index->words[i];

        if (strcmp(tempWord.word, query) == 0) {
            printf("The word '%s' appears %d time(s) in the file.\n", query, tempWord.count);
            return;
        }
    }

    printf("The word '%s' does not appear in the file.\n", query);
}

int main() {
    FILE *file;
    char ch;
    char query[MAX_WORD_LENGTH];

    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error: File not found.\n");
        return 1;
    }

    Index index;
    createIndex(&index, file);

    printf("Enter a word to search for: ");
    scanf("%s", query);

    searchIndex(&index, query);

    fclose(file);
    return 0;
}