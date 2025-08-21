//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 50
#define WORD_SEPARATOR " ,.!?:;()[]{}<>\t\n"

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    char word[MAX_WORD_LEN + 1];
    int word_count = 0;
    int in_word = 0;

    while (fscanf(file, "%s%*c", word) != EOF) {
        for (size_t i = 0; i < strlen(word); ++i) {
            if (isalpha(word[i])) {
                in_word = 1;
                break;
            }
        }

        if (!in_word) {
            continue;
        }

        for (size_t i = 0; i < strlen(word); ++i) {
            if (strchr(WORD_SEPARATOR, word[i]) != NULL) {
                in_word = 0;
                break;
            }
        }

        if (in_word) {
            ++word_count;
        }
    }

    printf("Word count: %d\n", word_count);

    fclose(file);
    return 0;
}