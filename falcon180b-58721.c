//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

void read_file(FILE *file, struct word_count words[]) {
    char line[MAX_WORD_LENGTH];
    char *word;
    char *token;
    int i = 0;

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            word = strtok(NULL, ",.?!;:");
            if (word!= NULL && strlen(word) > 0) {
                for (token = word; *token!= '\0'; token++) {
                    if (isalpha(*token)) {
                        *token = tolower(*token);
                    }
                }
                if (i < MAX_WORDS) {
                    strcpy(words[i].word, word);
                    words[i].count = 1;
                    i++;
                } else {
                    printf("Too many words!\n");
                    exit(1);
                }
            }
        }
    }
}

void print_word_counts(struct word_count words[], int num_words) {
    int i;

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    struct word_count words[MAX_WORDS];
    int num_words = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    read_file(file, words);
    fclose(file);

    print_word_counts(words, num_words);

    return 0;
}