//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

void read_words(FILE *fp, struct word words[MAX_WORDS]) {
    char line[100];
    int i = 0;

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *word = strtok(line, ",.?!;:");

        while (word!= NULL) {
            if (strlen(word) <= MAX_WORD_LENGTH) {
                int j;
                for (j = 0; j < i; j++) {
                    if (strcmp(words[j].word, word) == 0) {
                        words[j].count++;
                        break;
                    }
                }

                if (j == i) {
                    strcpy(words[i].word, word);
                    words[i].count = 1;
                    i++;
                }
            }

            word = strtok(NULL, ",.?!;:");
        }
    }
}

void print_misspelled_words(struct word words[MAX_WORDS], int count) {
    int i;

    for (i = 0; i < count; i++) {
        if (words[i].count == 1) {
            printf("%s\n", words[i].word);
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    struct word words[MAX_WORDS];
    int count = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");

    if (fp == NULL) {
        printf("Error: Cannot open file '%s'.\n", argv[1]);
        return 1;
    }

    read_words(fp, words);

    fclose(fp);

    count = 0;

    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 1) {
            continue;
        }

        count++;
    }

    if (count == 0) {
        printf("No misspelled words found.\n");
    } else {
        printf("Misspelled words:\n");
        print_misspelled_words(words, count);
    }

    return 0;
}