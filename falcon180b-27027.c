//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word_t {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

struct word_t words[MAX_WORDS];
int num_words = 0;

void read_file(char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    char line[1000];
    while (fgets(line, sizeof(line), file)!= NULL) {
        int i = 0;
        while (isspace(line[i])) {
            i++;
        }
        int j = 0;
        while (line[i]!= '\0' &&!isspace(line[i])) {
            words[num_words].word[j++] = tolower(line[i]);
            i++;
        }
        words[num_words].word[j] = '\0';
        words[num_words].frequency = 1;
        num_words++;
    }

    fclose(file);
}

void sort_words() {
    for (int i = 0; i < num_words - 1; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (strcmp(words[i].word, words[j].word) > 0) {
                struct word_t temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }
}

void print_words() {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    read_file(argv[1]);
    sort_words();
    print_words();

    return 0;
}