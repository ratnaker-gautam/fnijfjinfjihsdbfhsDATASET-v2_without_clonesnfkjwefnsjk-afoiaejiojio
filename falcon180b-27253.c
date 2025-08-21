//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

void read_file(FILE *file, struct word_count words[]) {
    char line[1000];
    char *word;
    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < strlen(word); i++) {
                if (word[i] >= 'a' && word[i] <= 'z') {
                    word[i] = toupper(word[i]);
                }
            }
            int found = 0;
            for (i = 0; i < MAX_WORDS &&!found; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    found = 1;
                }
            }
            if (!found) {
                if (i < MAX_WORDS) {
                    strcpy(words[i].word, word);
                    words[i].count = 1;
                }
            }
            word = strtok(NULL, ",.?!;:");
        }
    }
}

void print_word_counts(struct word_count words[]) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    struct word_count words[MAX_WORDS];
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }
    read_file(file, words);
    fclose(file);
    print_word_counts(words);
    return 0;
}