//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

char words[MAX_WORDS][MAX_WORD_LENGTH];
int num_words = 0;

void read_words(FILE *file) {
    char word[MAX_WORD_LENGTH];
    char ch;
    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            strcpy(word, "");
            ungetc(ch, file);
            while ((ch = fgetc(file))!= EOF && isalnum(ch)) {
                strcat(word, tolower(ch));
            }
            strcpy(words[num_words], word);
            num_words++;
        }
    }
}

void print_words() {
    for (int i = 0; i < num_words; i++) {
        printf("%s ", words[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    read_words(file);
    fclose(file);

    print_words();

    return 0;
}