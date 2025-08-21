//MISTRAL-7B DATASET v1.0 Category: Text Summarizer ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

struct word {
    char word[MAX_WORD_LENGTH];
    int freq;
};

void process_line(struct word words[], int words_count, char line[]) {
    int current_word = 0;
    char word[MAX_WORD_LENGTH];

    for (int i = 0; i < strlen(line) && current_word < words_count; i++) {
        if (isalpha(line[i])) {
            word[current_word++] = tolower(line[i]);

            if (current_word >= MAX_WORD_LENGTH) {
                printf("Word too long: %s\n", line);
                return;
            }

            if (words[current_word - 1].freq > 0 && strcmp(words[current_word - 1].word, word) == 0) {
                words[current_word - 1].freq++;
            } else {
                if (current_word > 0) {
                    words[current_word - 1].freq /= 2;
                }

                strcpy(words[current_word].word, word);
                words[current_word].freq = 1;
                current_word++;
            }
        }
    }
}

int main() {
    struct word words[MAX_WORDS];
    int words_count = 0;
    char line[1024];
    bool first_line = true;

    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (feof(stdin)) {
            break;
        }

        process_line(words, words_count, line);

        if (first_line) {
            first_line = false;
            continue;
        }

        int output_words_count = 0;
        for (int i = 0; i < words_count; i++) {
            if (words[i].freq > 5) {
                printf("%s ", words[i].word);
                output_words_count++;
            }
        }

        printf("\n");
        words_count = 0;
    }

    return 0;
}