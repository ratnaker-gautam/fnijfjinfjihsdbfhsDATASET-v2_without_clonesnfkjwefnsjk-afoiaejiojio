//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_index {
    char word[MAX_WORD_LENGTH];
    int count;
};

struct word_index *create_index(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    struct word_index *index = malloc(MAX_WORDS * sizeof(struct word_index));
    memset(index, 0, MAX_WORDS * sizeof(struct word_index));

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word)!= EOF) {
        for (int i = 0; i < strlen(word); i++) {
            word[i] = tolower(word[i]);
        }
        int index_word = hash(word);
        index[index_word].count++;
    }

    fclose(file);
    return index;
}

int hash(char *word) {
    int hash_value = 0;
    for (int i = 0; i < strlen(word); i++) {
        hash_value += word[i];
    }
    return hash_value % MAX_WORDS;
}

void search_index(struct word_index *index, char *query) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (index[i].count > 0) {
            printf("Word: %s, Count: %d\n", index[i].word, index[i].count);
        }
    }
}

int main() {
    char filename[MAX_WORD_LENGTH];
    printf("Enter filename: ");
    scanf("%s", filename);

    struct word_index *index = create_index(filename);

    char query[MAX_WORD_LENGTH];
    printf("Enter query: ");
    scanf("%s", query);

    search_index(index, query);

    return 0;
}