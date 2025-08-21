//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 50
#define MAX_DICTIONARY_SIZE 100000

typedef struct {
    char word[MAX_WORD_LENGTH+1];
    bool is_correct;
} DictionaryEntry;

DictionaryEntry dictionary[MAX_DICTIONARY_SIZE];
int num_words;

void load_dictionary(char *filename) {
    FILE *file;
    char word[MAX_WORD_LENGTH+1];
    int index = 0;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open dictionary file.\n");
        exit(1);
    }

    while (fscanf(file, "%s", word) == 1) {
        dictionary[index].word[0] = tolower(word[0]);
        strcpy(dictionary[index].word + 1, word + 1);
        dictionary[index].is_correct = true;
        index++;
    }

    num_words = index;
    fclose(file);
}

bool is_word(char *word) {
    for (int i = 0; i < strlen(word); i++) {
        if (!isalpha(word[i])) {
            return false;
        }
    }
    return true;
}

void check_spelling(char *text) {
    char word[MAX_WORD_LENGTH+1];
    int index = 0;
    bool in_word = false;

    while (*text) {
        if (isalpha(*text)) {
            if (!in_word) {
                in_word = true;
                strcpy(word, "");
            }
            strcat(word, tolower(*text));
        } else {
            in_word = false;
            if (strlen(word) > 0) {
                check_word(word);
            }
        }
        text++;
    }

    if (in_word && strlen(word) > 0) {
        check_word(word);
    }
}

void check_word(char *word) {
    int index = 0;
    bool found = false;

    while (index < num_words &&!found) {
        if (strcmp(dictionary[index].word, word) == 0) {
            found = true;
        } else {
            index++;
        }
    }

    if (!found) {
        printf("%s is not in the dictionary.\n", word);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return 1;
    }

    load_dictionary(argv[1]);

    FILE *text_file;
    char line[1000];
    char word[MAX_WORD_LENGTH+1];

    text_file = fopen(argv[2], "r");
    if (text_file == NULL) {
        printf("Error: could not open text file.\n");
        return 1;
    }

    while (fgets(line, 1000, text_file)!= NULL) {
        int i = 0;
        while (i < strlen(line)) {
            if (is_word(line + i)) {
                strcpy(word, "");
                while (is_word(line + i)) {
                    strcat(word, tolower(line[i]));
                    i++;
                }
                check_spelling(word);
                i += strlen(word) - 1;
            } else {
                i++;
            }
        }
    }

    fclose(text_file);

    return 0;
}