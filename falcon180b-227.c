//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 20
#define DICTIONARY_FILE "dictionary.txt"

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void readDictionary(WordCount *dictionary, int *size) {
    FILE *file = fopen(DICTIONARY_FILE, "r");
    if (file == NULL) {
        printf("Error: Could not open dictionary file.\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH + 1];
    while (fgets(line, sizeof(line), file)!= NULL) {
        line[strcspn(line, "\n")] = '\0';

        WordCount wordCount = {
           .word = line,
           .count = 0
        };

        int i;
        for (i = 0; i < *size; i++) {
            if (strcmp(wordCount.word, dictionary[i].word) == 0) {
                dictionary[i].count++;
                break;
            }
        }

        if (i == *size) {
            if (*size >= MAX_WORD_LENGTH) {
                printf("Error: Dictionary is full.\n");
                exit(1);
            }

            strcpy(dictionary[*size].word, line);
            dictionary[*size].count = 1;
            (*size)++;
        }
    }

    fclose(file);
}

int main() {
    char text[1024];
    printf("Enter a text to spell check: ");
    fgets(text, sizeof(text), stdin);

    WordCount dictionary[MAX_WORD_LENGTH];
    int dictionarySize = 0;
    readDictionary(dictionary, &dictionarySize);

    char *token;
    char *delimiter = ",.?!;:";
    token = strtok(text, delimiter);

    while (token!= NULL) {
        int i;
        for (i = 0; i < dictionarySize; i++) {
            if (strcmp(token, dictionary[i].word) == 0) {
                printf("%s (correct)\n", token);
            } else if (strlen(token) > 1 && strcmp(token, "i'm")!= 0 && strcmp(token, "you're")!= 0 && strcmp(token, "they're")!= 0) {
                printf("%s (incorrect)\n", token);
            }
        }

        token = strtok(NULL, delimiter);
    }

    return 0;
}