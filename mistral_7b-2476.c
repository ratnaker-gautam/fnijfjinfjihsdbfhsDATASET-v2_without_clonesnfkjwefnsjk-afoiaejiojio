//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

struct word_t {
    char word[WORD_LENGTH];
    int count;
};

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        if (isupper((unsigned char)str[i]))
            str[i] += 32;
    }
}

int main() {
    FILE *file;
    struct word_t word_list[MAX_WORDS];
    int num_words = 0;

    if ((file = fopen("input.txt", "r")) == NULL) {
        fprintf(stderr, "Could not open file\n");
        return 1;
    }

    char line[1024];
    char *word;

    while (fgets(line, sizeof(line), file)) {
        toLowerCase(line);
        word = strtok(line, " ,.;:!?");
        while (word != NULL) {
            int found = 0;
            for (int i = 0; i < num_words; i++) {
                if (strcmp(word_list[i].word, word) == 0) {
                    word_list[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                if (num_words >= MAX_WORDS) {
                    fprintf(stderr, "Max number of words reached\n");
                    return 1;
                }
                strcpy(word_list[num_words].word, word);
                word_list[num_words].count = 1;
                num_words++;
            }
            word = strtok(NULL, " ,.;:!?");
        }
    }

    printf("Word frequencies:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_list[i].word, word_list[i].count);
    }

    fclose(file);
    return 0;
}