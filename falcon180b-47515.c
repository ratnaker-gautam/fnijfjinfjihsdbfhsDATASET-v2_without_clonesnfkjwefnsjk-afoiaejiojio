//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

typedef struct {
    Word words[MAX_WORDS];
    int num_words;
} Index;

void init_index(Index* index) {
    index->num_words = 0;
}

void add_word(Index* index, const char* word) {
    Word* new_word = &index->words[index->num_words];
    strncpy(new_word->word, word, MAX_WORD_LENGTH);
    new_word->count = 1;
    index->num_words++;
}

void load_index(Index* index, const char* filename) {
    FILE* file = fopen(filename, "r");
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        char* word = strtok(line, ",.?!;");
        while (word!= NULL) {
            add_word(index, word);
            word = strtok(NULL, ",.?!;");
        }
    }
    fclose(file);
}

void search_index(Index* index, const char* query) {
    char lower_query[MAX_WORD_LENGTH];
    strncpy(lower_query, query, MAX_WORD_LENGTH);
    for (int i = 0; i < strlen(lower_query); i++) {
        lower_query[i] = tolower(lower_query[i]);
    }
    Word* result = NULL;
    for (int i = 0; i < index->num_words; i++) {
        if (strcmp(index->words[i].word, lower_query) == 0) {
            result = &index->words[i];
            break;
        }
    }
    if (result!= NULL) {
        printf("Found %d occurrences of '%s'\n", result->count, result->word);
    } else {
        printf("No results found for '%s'\n", query);
    }
}

int main() {
    Index index;
    init_index(&index);
    load_index(&index, "index.txt");
    char query[MAX_WORD_LENGTH];
    while (1) {
        printf("Enter a search query: ");
        scanf("%s", query);
        search_index(&index, query);
    }
    return 0;
}