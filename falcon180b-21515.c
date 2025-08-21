//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: high level of detail
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define DICT_FILE "dictionary.txt"

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_correct;
} Word;

Word dict[10000];
int dict_size;

void load_dict(void) {
    FILE *dict_file;
    char line[MAX_WORD_LENGTH];
    int i = 0;

    dict_file = fopen(DICT_FILE, "r");
    if (dict_file == NULL) {
        printf("Error: could not open dictionary file\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, dict_file)!= NULL) {
        line[strcspn(line, "\n")] = '\0';
        strcpy(dict[i].word, line);
        dict[i].is_correct = true;
        i++;
    }

    dict_size = i;
    fclose(dict_file);
}

void is_word_correct(char *word) {
    int i;
    for (i = 0; i < dict_size; i++) {
        if (strcmp(dict[i].word, word) == 0) {
            printf("%s is correct\n", word);
            return;
        }
    }
    printf("%s is not correct\n", word);
}

int main(int argc, char *argv[]) {
    char input_line[MAX_WORD_LENGTH];
    char *word;
    int i;

    load_dict();

    printf("Enter text to spell check:\n");
    fgets(input_line, MAX_WORD_LENGTH, stdin);

    word = strtok(input_line, " ");
    while (word!= NULL) {
        is_word_correct(word);
        word = strtok(NULL, " ");
    }

    return 0;
}