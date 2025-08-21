//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#define MAX_LINE_LEN 4096
#define MAX_WORD_LEN 256
#define MAX_HISTORY_LEN 100

struct word {
    char word[MAX_WORD_LEN];
    int count;
};

struct history {
    char line[MAX_LINE_LEN];
    struct word words[MAX_WORD_LEN];
    int num_words;
};

struct history history[MAX_HISTORY_LEN];
int num_history = 0;

void add_history(char* line) {
    if (num_history >= MAX_HISTORY_LEN) {
        return;
    }

    struct history* new_history = &history[num_history++];
    strcpy(new_history->line, line);

    char* word = strtok(line, " ");
    int num_words = 0;

    while (word!= NULL) {
        if (num_words >= MAX_WORD_LEN) {
            break;
        }

        struct word* new_word = &new_history->words[num_words++];
        strcpy(new_word->word, word);
        new_word->count = 1;

        word = strtok(NULL, " ");
    }
}

void search_history(char* search_term) {
    for (int i = 0; i < num_history; i++) {
        struct history* history_entry = &history[i];

        for (int j = 0; j < history_entry->num_words; j++) {
            struct word* word = &history_entry->words[j];

            if (strcmp(word->word, search_term) == 0) {
                printf("Line %d: %s\n", i + 1, history_entry->line);
                break;
            }
        }
    }
}

int main() {
    char input_line[MAX_LINE_LEN];
    while (fgets(input_line, MAX_LINE_LEN, stdin)!= NULL) {
        add_history(input_line);
    }

    char search_term[MAX_WORD_LEN];
    printf("Enter a search term: ");
    fgets(search_term, MAX_WORD_LEN, stdin);
    search_term[strcspn(search_term, "\n")] = '\0';

    search_history(search_term);

    return 0;
}