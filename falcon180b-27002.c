//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char english[MAX_WORD_LENGTH];
    char cat[MAX_WORD_LENGTH];
} Word;

Word words[MAX_WORDS];
int num_words = 0;

void load_words() {
    FILE *file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error loading words file\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *english = strtok(line, " ");
        char *cat = strtok(NULL, " ");

        if (english == NULL || cat == NULL) {
            continue;
        }

        strcpy(words[num_words].english, english);
        strcpy(words[num_words].cat, cat);

        num_words++;
    }

    fclose(file);
}

void translate(char *sentence) {
    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(token, words[i].english) == 0) {
                printf("%s ", words[i].cat);
                break;
            }
        }

        if (i == num_words) {
            printf("%s ", token);
        }

        token = strtok(NULL, " ");
    }

    printf("\n");
}

int main() {
    load_words();

    char input[MAX_WORD_LENGTH];
    while (1) {
        printf("Enter a sentence to translate: ");
        fgets(input, MAX_WORD_LENGTH, stdin);

        translate(input);
    }

    return 0;
}