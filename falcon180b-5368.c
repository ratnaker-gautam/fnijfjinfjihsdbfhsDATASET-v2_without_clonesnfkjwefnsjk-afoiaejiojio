//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20
#define MAX_THEORIES 10

char words[MAX_WORDS][MAX_WORD_LENGTH];
int num_words = 0;

void load_words(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        exit(1);
    }

    char line[1024];
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, " \t\r\n\f\v");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Warning: reached maximum number of words (%d)\n", MAX_WORDS);
                break;
            }
            strcpy(words[num_words], word);
            num_words++;
            word = strtok(NULL, " \t\r\n\f\v");
        }
    }

    fclose(file);
}

void generate_theory(int length) {
    char theory[MAX_THEORIES][MAX_WORD_LENGTH * length];
    int num_theories = 0;

    srand(time(NULL));
    for (int i = 0; i < length; i++) {
        int word_index = rand() % num_words;
        strcpy(theory[num_theories], words[word_index]);
        num_theories++;
    }

    for (int i = 0; i < num_theories; i++) {
        printf("%s ", theory[i]);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <word_file> <theory_length>\n", argv[0]);
        return 1;
    }

    load_words(argv[1]);

    int theory_length = atoi(argv[2]);
    if (theory_length <= 0 || theory_length > MAX_WORD_LENGTH) {
        printf("Error: invalid theory length\n");
        return 1;
    }

    generate_theory(theory_length);

    return 0;
}