//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

struct word {
    char word[MAX_WORD_LEN];
    int index;
};

struct index {
    struct word *words;
    int num_words;
};

int create_index(struct index *index) {
    index->words = (struct word *) malloc(MAX_WORDS * sizeof(struct word));
    if (!index->words) {
        printf("Error: Failed to allocate memory for index.\n");
        return 1;
    }
    index->num_words = 0;
    return 0;
}

int add_word(struct index *index, char *word) {
    if (index->num_words >= MAX_WORDS) {
        printf("Error: Index is full.\n");
        return 1;
    }
    struct word *new_word = &index->words[index->num_words];
    strcpy(new_word->word, word);
    new_word->index = index->num_words;
    index->num_words++;
    return 0;
}

int search_index(struct index *index, char *query) {
    int i;
    char *token = strtok(query, " ");
    while (token) {
        for (i = 0; i < index->num_words; i++) {
            if (strcmp(index->words[i].word, token) == 0) {
                printf("%s: ", index->words[i].word);
                while (i < index->num_words && strcmp(index->words[i].word, token) == 0) {
                    printf("%d ", index->words[i].index);
                    i++;
                }
                printf("\n");
            }
        }
        token = strtok(NULL, " ");
    }
    return 0;
}

int main() {
    struct index index;
    if (create_index(&index)) {
        return 1;
    }
    char text[] = "The quick brown fox jumps over the lazy dog. The lazy dog barks at the quick brown fox.";
    char *word = strtok(text, " ");
    while (word) {
        if (add_word(&index, word)) {
            printf("Error: Failed to add word to index.\n");
            return 1;
        }
        word = strtok(NULL, " ");
    }
    printf("Searching for 'fox'...\n");
    search_index(&index, "fox");
    printf("Searching for 'dog'...\n");
    search_index(&index, "dog");
    free(index.words);
    return 0;
}