//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    char translation[MAX_WORD_LENGTH];
} word_t;

void load_words(word_t* words, int count) {
    FILE* file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error loading words file\n");
        exit(1);
    }
    char line[MAX_WORD_LENGTH];
    int i = 0;
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        if (i >= count) {
            break;
        }
        word_t* word = &words[i];
        strcpy(word->word, line);
        i++;
    }
    fclose(file);
}

int main() {
    word_t words[MAX_WORDS];
    load_words(words, 3);
    char input[MAX_WORD_LENGTH];
    while (1) {
        printf("Enter a sentence: ");
        fgets(input, MAX_WORD_LENGTH, stdin);
        char* token = strtok(input, " ");
        while (token!= NULL) {
            int i = 0;
            while (i < 3 && strcmp(token, words[i].word)!= 0) {
                i++;
            }
            if (i < 3) {
                printf("%s -> %s\n", token, words[i].translation);
            } else {
                printf("%s ->???\n", token);
            }
            token = strtok(NULL, " ");
        }
    }
    return 0;
}