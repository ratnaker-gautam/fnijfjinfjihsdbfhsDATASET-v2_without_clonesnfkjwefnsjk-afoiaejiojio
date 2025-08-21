//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: calm
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

int word_count = 0;
char words[MAX_WORDS][MAX_WORD_LENGTH];

void add_word(char *word) {
    int i;
    for (i = 0; i < word_count; i++) {
        if (strcmp(words[i], word) == 0) {
            return;
        }
    }
    strcpy(words[word_count], word);
    word_count++;
}

int main(int argc, char *argv[]) {
    FILE *file;
    char ch;
    char word[MAX_WORD_LENGTH];
    int in_word = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while ((ch = fgetc(file))!= EOF) {
        if (isspace(ch)) {
            if (in_word) {
                in_word = 0;
                word[strcspn(word, "\n")] = '\0';
                add_word(word);
            }
        } else if (!in_word) {
            in_word = 1;
            strcpy(word, "");
            strncat(word, &ch, 1);
        } else {
            strncat(word, &ch, 1);
        }
    }

    if (in_word) {
        word[strcspn(word, "\n")] = '\0';
        add_word(word);
    }

    fclose(file);

    printf("Total words: %d\n", word_count);

    return 0;
}