//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

struct word {
    char english[MAX_WORD_LENGTH];
    char cat[MAX_WORD_LENGTH];
};

int main() {
    struct word words[MAX_WORDS];
    int num_words = 0;

    FILE *fp = fopen("words.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open words.txt\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: too many words in words.txt\n");
                exit(1);
            }
            strcpy(words[num_words].english, token);
            strcpy(words[num_words].cat, "");
            num_words++;
            token = strtok(NULL, " ");
        }
    }

    fclose(fp);

    printf("Enter a sentence to translate:\n");
    char sentence[MAX_WORD_LENGTH];
    fgets(sentence, MAX_WORD_LENGTH, stdin);

    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(token, words[i].english) == 0) {
                printf("%s -> %s\n", token, words[i].cat);
                break;
            }
        }
        if (i == num_words) {
            printf("%s ->???\n", token);
        }
        token = strtok(NULL, " ");
    }

    return 0;
}