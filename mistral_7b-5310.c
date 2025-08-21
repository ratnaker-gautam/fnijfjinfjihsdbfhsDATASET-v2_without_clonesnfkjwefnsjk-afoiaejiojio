//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct Word {
    char word[WORD_LENGTH];
    int count;
} Word;

bool is_alpha(char c) {
    return (isalpha(c) || isdigit(c) || c == '_');
}

int extract_word(const char *line, int start, Word *words) {
    int i = start;
    int len = 0;

    while (is_alpha(line[i]) || line[i] == '_') {
        if (++i >= WORD_LENGTH) {
            return -1;
        }
        words[words->count].word[len++] = line[i];
    }

    words[words->count].word[len] = '\0';
    words->count++;

    while (isspace(line[i])) {
        if (++i >= WORD_LENGTH + start) {
            return words->count;
        }
    }

    return i;
}

int main() {
    char filename[100];
    FILE *file;
    Word words[MAX_WORDS] = {{"", 0}};

    printf("Enter the file name: ");
    scanf("%s", filename);

    file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    int line_start = 0;
    char line[1024];
    int word_count = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        int i = 0;
        while (isspace(line[i])) {
            if (++i >= sizeof(line)) {
                break;
            }
        }
        line_start = i;

        int pos = extract_word(line, i, &words[word_count]);
        if (pos < 0) {
            break;
        }

        for (int j = 0; j < word_count; ++j) {
            if (strcmp(words[j].word, words[pos].word) == 0) {
                words[j].count++;
                break;
            }
        }
    }

    fclose(file);

    printf("\nWord frequencies:\n");
    for (int i = 0; i < word_count; ++i) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}