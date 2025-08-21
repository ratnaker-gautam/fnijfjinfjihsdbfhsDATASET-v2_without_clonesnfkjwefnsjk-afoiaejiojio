//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: genious
#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>
#include<stdbool.h>
#define MAX_WORDS 1000

typedef struct word {
    char *english;
    char *alien;
    int count;
} Word;

void loadWords(Word words[]) {
    FILE *file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error loading words file.\n");
        exit(1);
    }
    char line[100];
    int i = 0;
    while (fgets(line, 100, file)!= NULL) {
        words[i].english = strdup(line);
        words[i].alien = (char*)malloc(100*sizeof(char));
        words[i].count = 0;
        i++;
    }
    fclose(file);
}

void saveWords(Word words[]) {
    FILE *file = fopen("words.txt", "w");
    if (file == NULL) {
        printf("Error saving words file.\n");
        exit(1);
    }
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].english!= NULL) {
            fprintf(file, "%s\n", words[i].english);
        }
    }
    fclose(file);
}

bool compareWords(const void *a, const void *b) {
    return strcmp(*(char**)a, *(char**)b) > 0;
}

void translate(char* text) {
    Word words[MAX_WORDS];
    loadWords(words);
    qsort(words, MAX_WORDS, sizeof(Word), compareWords);
    char *token = strtok(text, " ");
    while (token!= NULL) {
        for (int i = 0; i < MAX_WORDS; i++) {
            if (strcmp(token, words[i].english) == 0) {
                printf("%s ", words[i].alien);
                words[i].count++;
                break;
            }
        }
        token = strtok(NULL, " ");
    }
    saveWords(words);
}

int main() {
    char text[1000];
    printf("Enter text to translate:\n");
    fgets(text, 1000, stdin);
    translate(text);
    return 0;
}