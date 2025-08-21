//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_CONS_LEN 1000
#define WORD_FILE "words.txt"

char *words[MAX_WORDS];
int num_words;

void load_words() {
    FILE *fp;
    char line[1024];
    int i = 0;

    fp = fopen(WORD_FILE, "r");
    if (fp == NULL) {
        printf("Error loading word file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *word = strtok(line, ",.?!;:");

        while (word!= NULL) {
            if (i >= MAX_WORDS) {
                printf("Error: Too many words in file.\n");
                exit(1);
            }

            words[i++] = strdup(word);

            word = strtok(NULL, ",.?!;:");
        }
    }

    num_words = i;
    fclose(fp);
}

void generate_conspiracy() {
    int i, j;
    char theory[MAX_CONS_LEN];

    srand(time(NULL));
    i = rand() % num_words;
    j = rand() % num_words;

    strcpy(theory, words[i]);
    strcat(theory, " ");
    strcat(theory, words[j]);

    for (i = 0; i < strlen(theory); i++) {
        if (isalpha(theory[i])) {
            theory[i] = toupper(theory[i]);
        }
    }

    printf("New Conspiracy Theory: %s\n", theory);
}

int main() {
    load_words();

    while (1) {
        generate_conspiracy();
    }

    return 0;
}