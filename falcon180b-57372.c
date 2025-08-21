//Falcon-180B DATASET v1.0 Category: Text processing ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_LINE_LEN 1000
#define MAX_WORDS 1000

typedef struct {
    char *word;
    int count;
} word_count_t;

word_count_t *words = NULL;
int num_words = 0;

void add_word(char *word) {
    if (num_words >= MAX_WORDS) {
        printf("Error: Too many words. Cannot add %s.\n", word);
        return;
    }

    int len = strlen(word);
    if (len > MAX_WORD_LEN) {
        printf("Error: Word %s is too long. Cannot add.\n", word);
        return;
    }

    word_count_t *new_word = malloc(sizeof(word_count_t));
    new_word->word = malloc(len + 1);
    strcpy(new_word->word, word);
    new_word->count = 1;

    words = realloc(words, sizeof(word_count_t) * ++num_words);
    words[num_words - 1] = *new_word;
}

void print_word_counts() {
    printf("Word counts:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, stdin)!= NULL) {
        int len = strlen(line);
        if (len > MAX_LINE_LEN) {
            printf("Error: Line is too long. Cannot process.\n");
            continue;
        }

        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int word_len = strlen(word);
            if (word_len > MAX_WORD_LEN) {
                printf("Error: Word %s is too long. Skipping.\n", word);
                word = strtok(NULL, ",.?!;:");
                continue;
            }

            char *lower_word = malloc(word_len + 1);
            strcpy(lower_word, word);
            for (int i = 0; i < word_len; i++) {
                lower_word[i] = tolower(lower_word[i]);
            }

            word_count_t *existing_word = NULL;
            for (int i = 0; i < num_words; i++) {
                if (strcmp(lower_word, words[i].word) == 0) {
                    existing_word = &words[i];
                    break;
                }
            }

            if (existing_word == NULL) {
                add_word(lower_word);
            } else {
                existing_word->count++;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    print_word_counts();

    return 0;
}