//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

struct word dictionary[MAX_WORDS];
int num_words = 0;

void load_dictionary(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open dictionary file.\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int i = 0;
        while (isspace(line[i])) {
            i++;
        }
        int j = 0;
        while (line[i]!= '\0' && line[i]!= '\n' && j < MAX_WORD_LENGTH) {
            dictionary[num_words].word[j] = tolower(line[i]);
            i++;
            j++;
        }
        dictionary[num_words].word[j] = '\0';
        dictionary[num_words].count = 0;
        num_words++;
    }

    fclose(file);
}

void spell_check(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int i = 0;
        while (isspace(line[i])) {
            i++;
        }
        while (line[i]!= '\0') {
            int j = 0;
            while (isalpha(line[i])) {
                if (dictionary[num_words - 1].word[j] == tolower(line[i])) {
                    j++;
                    if (dictionary[num_words - 1].word[j] == '\0') {
                        printf("Correct spelling: %s\n", dictionary[num_words - 1].word);
                    }
                } else {
                    printf("Incorrect spelling: ");
                    while (isalpha(line[i])) {
                        printf("%c", tolower(line[i]));
                        i++;
                    }
                    printf("\n");
                    break;
                }
                i++;
            }
        }
    }

    fclose(file);
}

int main(int argc, char **argv) {
    if (argc < 3) {
        printf("Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        exit(1);
    }

    load_dictionary(argv[1]);

    spell_check(argv[2]);

    return 0;
}