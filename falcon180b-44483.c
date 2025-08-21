//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

Word words[MAX_WORDS];
int num_words = 0;

void add_word(char *word) {
    if (num_words >= MAX_WORDS) {
        printf("Error: Too many words.\n");
        exit(1);
    }
    strcpy(words[num_words].word, word);
    words[num_words].count = 1;
    num_words++;
}

int compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void spell_check(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", filename);
        exit(1);
    }

    char line[1024];
    while (fgets(line, sizeof(line), file)!= NULL) {
        int len = strlen(line);
        int word_start = 0;
        while (word_start < len) {
            char *word_end = line + word_start;
            while (word_end < line + len && isalnum(*word_end)) {
                word_end++;
            }
            int word_len = word_end - line - word_start;
            if (word_len > 0 && word_len <= MAX_WORD_LENGTH) {
                char word[MAX_WORD_LENGTH];
                strncpy(word, line + word_start, word_len);
                word[word_len] = '\0';
                for (int i = 0; i < word_len; i++) {
                    word[i] = tolower(word[i]);
                }
                add_word(word);
            }
            word_start = word_end;
        }
    }

    fclose(file);

    qsort(words, num_words, sizeof(Word), compare_words);

    for (int i = 0; i < num_words; i++) {
        if (words[i].count > 1) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    spell_check(argv[1]);

    return 0;
}