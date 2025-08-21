//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000

struct word_count {
    char word[50];
    int count;
};

void read_file(FILE *file, struct word_count words[MAX_WORDS]) {
    char line[100];
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            int i;
            for (i = 0; i < strlen(token); i++) {
                if (!isalpha(token[i])) {
                    token[i] = '\0';
                    break;
                }
            }
            int found = 0;
            for (i = 0; i < MAX_WORDS; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                if (i < MAX_WORDS) {
                    strcpy(words[i].word, token);
                    words[i].count = 1;
                    i++;
                } else {
                    printf("Max words limit reached\n");
                }
            }
            token = strtok(NULL, ",.?!;:");
        }
    }
}

void print_word_count(struct word_count words[MAX_WORDS]) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }
    struct word_count words[MAX_WORDS];
    read_file(file, words);
    fclose(file);
    print_word_count(words);
    return 0;
}