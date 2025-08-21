//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100

struct word {
    char word[MAX_WORD_LEN];
    int count;
};

void read_file(FILE* file, struct word* words) {
    char ch;
    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            char word[MAX_WORD_LEN];
            int len = 0;
            while (isalpha(ch)) {
                word[len++] = tolower(ch);
                ch = fgetc(file);
            }
            word[len] = '\0';
            for (int i = 0; i < MAX_WORD_LEN; i++) {
                if (words[i].word[0] == '\0') {
                    strcpy(words[i].word, word);
                    words[i].count = 1;
                    break;
                } else if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }
        }
    }
}

void print_word_counts(struct word* words) {
    for (int i = 0; i < MAX_WORD_LEN; i++) {
        if (words[i].word[0]!= '\0') {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    struct word words[MAX_WORD_LEN];
    memset(words, 0, sizeof(words));

    read_file(file, words);

    fclose(file);

    print_word_counts(words);

    return 0;
}