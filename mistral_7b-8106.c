//MISTRAL-7B DATASET v1.0 Category: Cat Language Translator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_WORDS 10000
#define BUFFER_SIZE 100

typedef struct {
    char word[BUFFER_SIZE];
    int count;
} Word;

Word word_list[MAX_WORDS];
int num_words = 0;

void process_file(char *filename) {
    FILE *fp = fopen(filename, "r");

    if (fp == NULL) {
        printf("Error: Could not open file %s\n", filename);
        return;
    }

    char buffer[BUFFER_SIZE];
    char *token;

    while (fgets(buffer, BUFFER_SIZE, fp) != NULL) {
        token = strtok(buffer, " \t\n\r.,;:!?");

        while (token != NULL) {
            int i;

            for (i = 0; i < num_words; i++) {
                if (strcmp(token, word_list[i].word) == 0) {
                    word_list[i].count++;
                    goto next_token;
                }
            }

            if (strlen(token) > BUFFER_SIZE - 3) {
                printf("Warning: Word '%s' is too long, truncated.\n", token);
                strncpy(token, token, BUFFER_SIZE - 3);
                token[BUFFER_SIZE - 3] = '\0';
            }

            word_list[num_words].count = 1;
            strcpy(word_list[num_words].word, token);
            num_words++;

            if (num_words >= MAX_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                return;
            }

next_token:
            token = strtok(NULL, " \t\n\r.,;:!?");
        }
    }

    fclose(fp);
}

void save_to_file(char *filename) {
    FILE *fp = fopen(filename, "w");

    if (fp == NULL) {
        printf("Error: Could not open file %s for writing.\n", filename);
        return;
    }

    int i;

    for (i = 0; i < num_words; i++) {
        double frequency = (double) word_list[i].count / (double) (num_words * 100.0);

        fprintf(fp, "%s %.2f\n", word_list[i].word, frequency);
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    process_file(argv[1]);
    save_to_file("output.txt");

    return 0;
}