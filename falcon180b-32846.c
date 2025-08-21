//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

void read_file(FILE *file, struct word *words) {
    char line[MAX_WORD_LENGTH];
    char *token;
    int line_count = 0;

    while (fgets(line, MAX_WORD_LENGTH, file)) {
        line_count++;
        token = strtok(line, " \t\n\r");
        while (token!= NULL) {
            if (strlen(token) > MAX_WORD_LENGTH) {
                printf("Error: Word too long on line %d\n", line_count);
                exit(1);
            }
            int i;
            for (i = 0; i < MAX_WORD_LENGTH; i++) {
                if (!isalpha(token[i])) {
                    token[i] = '\0';
                }
            }
            int j = 0;
            while (words[j].word[0]!= '\0') {
                if (strcmp(words[j].word, token) == 0) {
                    words[j].count++;
                    break;
                }
                j++;
            }
            if (words[j].word[0] == '\0') {
                strcpy(words[j].word, token);
                words[j].count = 1;
            }
            token = strtok(NULL, " \t\n\r");
        }
    }
}

void print_word_counts(struct word *words) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].word[0]!= '\0') {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        exit(1);
    }

    struct word words[MAX_WORDS];
    memset(words, 0, sizeof(words));

    read_file(file, words);
    fclose(file);

    print_word_counts(words);

    return 0;
}