//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_LINE_LEN 1000

int is_word(char *word) {
    int len = strlen(word);
    if (len > 0 && isalpha(word[0])) {
        for (int i = 1; i < len; i++) {
            if (!isalpha(word[i])) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}

int count_words(char *line) {
    int count = 0;
    char *word = strtok(line, " \t\n\r\f");
    while (word!= NULL) {
        if (is_word(word)) {
            count++;
        }
        word = strtok(NULL, " \t\n\r\f");
    }
    return count;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s [filename]\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_LEN];
    int total_words = 0;
    while (fgets(line, MAX_LINE_LEN, file)!= NULL) {
        int words = count_words(line);
        total_words += words;
    }

    printf("Total words: %d\n", total_words);

    fclose(file);
    return 0;
}