//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 100

char *words[MAX_WORDS];
int num_words;

void generate_words() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char *token;

    file = fopen("words.txt", "r");

    if (file == NULL) {
        printf("Error: could not open words.txt\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        num_words++;
        words[num_words-1] = strdup(line);
    }

    fclose(file);
}

void generate_sentence() {
    int i, j;
    char sentence[MAX_SENTENCE_LENGTH];

    for (i = 0; i < num_words; i++) {
        strcpy(sentence, words[i]);

        for (j = i+1; j < num_words; j++) {
            strcat(sentence, " ");
            strcat(sentence, words[j]);
        }

        printf("%s\n", sentence);
    }
}

int main() {
    srand(time(NULL));
    generate_words();
    generate_sentence();

    return 0;
}