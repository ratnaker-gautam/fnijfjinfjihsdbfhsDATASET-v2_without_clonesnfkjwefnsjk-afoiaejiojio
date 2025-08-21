//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20
#define DICTIONARY_FILE "dictionary.txt"

typedef struct {
    char word[MAX_WORD_LENGTH];
    char translation[MAX_WORD_LENGTH];
} Word;

Word dictionary[MAX_WORDS];
int numWords;

void loadDictionary() {
    FILE *file = fopen(DICTIONARY_FILE, "r");
    if (file == NULL) {
        printf("Error loading dictionary\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    char *token;
    int i = 0;

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        token = strtok(line, " ");
        if (token!= NULL && strlen(token) > 0) {
            strcpy(dictionary[i].word, token);
            token = strtok(NULL, " ");
            if (token!= NULL && strlen(token) > 0) {
                strcpy(dictionary[i].translation, token);
            } else {
                strcpy(dictionary[i].translation, "");
            }
            i++;
        }
    }

    numWords = i;

    fclose(file);
}

void translate(char *sentence) {
    char word[MAX_WORD_LENGTH];
    char *token;
    int i = 0;

    token = strtok(sentence, " ");
    while (token!= NULL && i < numWords) {
        int j;
        for (j = 0; j < numWords; j++) {
            if (strcmp(token, dictionary[j].word) == 0) {
                printf("%s ", dictionary[j].translation);
                break;
            }
        }
        if (j == numWords) {
            printf("%s ", token);
        }
        token = strtok(NULL, " ");
        i++;
    }

    printf("\n");
}

int main() {
    loadDictionary();

    char sentence[1000];
    printf("Enter a sentence to translate:\n");
    fgets(sentence, sizeof(sentence), stdin);

    translate(sentence);

    return 0;
}