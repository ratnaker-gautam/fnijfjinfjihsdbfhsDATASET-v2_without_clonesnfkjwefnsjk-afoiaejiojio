//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_entry {
    char english[MAX_WORD_LENGTH];
    char cat[MAX_WORD_LENGTH];
};

int main() {
    FILE *input_file, *output_file;
    char line[MAX_WORD_LENGTH];
    char *word;
    struct word_entry dictionary[MAX_WORDS];
    int num_entries = 0;

    // Load dictionary from file
    input_file = fopen("dictionary.txt", "r");
    if (input_file == NULL) {
        printf("Error loading dictionary file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, input_file)!= NULL) {
        word = strtok(line, " ");
        if (word == NULL) {
            continue;
        }
        strcpy(dictionary[num_entries].english, word);
        word = strtok(NULL, " ");
        if (word == NULL) {
            continue;
        }
        strcpy(dictionary[num_entries].cat, word);
        num_entries++;
    }

    fclose(input_file);

    // Translate input sentences
    while (fgets(line, MAX_WORD_LENGTH, stdin)!= NULL) {
        char *sentence = strdup(line);
        char *token = strtok(sentence, " ");
        while (token!= NULL) {
            int i;
            for (i = 0; i < num_entries; i++) {
                if (strcmp(token, dictionary[i].english) == 0) {
                    printf("%s ", dictionary[i].cat);
                    break;
                }
            }
            if (i == num_entries) {
                printf("%s ", token);
            }
            token = strtok(NULL, " ");
        }
        printf("\n");
        free(sentence);
    }

    return 0;
}