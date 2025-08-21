//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

struct word {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

struct index {
    struct word *words[MAX_WORDS];
    int num_words;
};

void create_index(FILE *file, struct index *index) {
    char word[MAX_WORD_LENGTH];
    char line[MAX_WORD_LENGTH];
    int i = 0;
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *token = strtok(line, ",.?!;");
        while (token!= NULL) {
            strcpy(word, token);
            struct word *curr_word = index->words[i];
            if (curr_word == NULL) {
                curr_word = (struct word *)malloc(sizeof(struct word));
                index->words[i] = curr_word;
            }
            curr_word->frequency++;
            i++;
            token = strtok(NULL, ",.?!;");
        }
    }
    index->num_words = i;
}

void search_index(struct index *index, char *query) {
    int i = 0;
    while (i < index->num_words) {
        struct word *curr_word = index->words[i];
        if (strcmp(curr_word->word, query) == 0) {
            printf("Word: %s, Frequency: %d\n", curr_word->word, curr_word->frequency);
        }
        i++;
    }
}

int main() {
    FILE *file;
    file = fopen("RomeoAndJuliet.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }
    struct index index;
    create_index(file, &index);
    fclose(file);

    char query[MAX_WORD_LENGTH];
    printf("Enter a word to search for: ");
    scanf("%s", query);
    search_index(&index, query);

    return 0;
}