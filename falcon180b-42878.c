//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <omp.h>

#define MAX_WORDS 1000
#define MAX_SENTENCE_LENGTH 100
#define MAX_THREADS 4

char *words[MAX_WORDS];
int num_words;
int num_sentences;
char sentences[MAX_SENTENCE_LENGTH][MAX_SENTENCE_LENGTH];

void generate_sentence(int sentence_index) {
    int i, j;
    char *word;

    for (i = 0; i < MAX_SENTENCE_LENGTH; i++) {
        if (i == 0) {
            word = words[rand() % num_words];
            strcpy(sentences[sentence_index], word);
        } else {
            do {
                word = words[rand() % num_words];
            } while (strcmp(word, "the") == 0 || strcmp(word, "a") == 0 || strcmp(word, "an") == 0);
            strcat(sentences[sentence_index], " ");
            strcat(sentences[sentence_index], word);
        }
    }
}

int main(int argc, char **argv) {
    FILE *fp;
    char line[MAX_SENTENCE_LENGTH];
    int i, j, k;

    fp = fopen("dictionary.txt", "r");
    if (fp == NULL) {
        printf("Error: cannot open dictionary file.\n");
        exit(1);
    }

    i = 0;
    while (fgets(line, MAX_SENTENCE_LENGTH, fp)!= NULL) {
        words[i] = strdup(line);
        i++;
    }
    num_words = i;
    fclose(fp);

    srand(time(NULL));
    for (i = 0; i < num_sentences; i++) {
        generate_sentence(i);
    }

    for (i = 0; i < num_sentences; i++) {
        printf("Sentence %d: %s\n", i + 1, sentences[i]);
    }

    return 0;
}