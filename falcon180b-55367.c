//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define DICTIONARY_FILE "dictionary.txt"

typedef struct {
    char word[MAX_WORD_LEN];
    int is_correct;
} word_t;

void load_dictionary(word_t *dictionary, int *size) {
    FILE *fp;
    char line[MAX_WORD_LEN];
    int count = 0;

    fp = fopen(DICTIONARY_FILE, "r");
    if (fp == NULL) {
        printf("Error: could not open dictionary file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        line[strcspn(line, "\n")] = '\0';
        strcpy(dictionary[count].word, line);
        dictionary[count].is_correct = 1;
        count++;
    }

    fclose(fp);
    *size = count;
}

int main() {
    char text[100000];
    char *word;
    int i, j, size;
    word_t dictionary[100000];

    printf("Enter text to spell check:\n");
    fgets(text, sizeof(text), stdin);

    load_dictionary(dictionary, &size);

    word = strtok(text, ",.?!;:");
    while (word!= NULL) {
        for (i = 0; i < size; i++) {
            if (strcasecmp(word, dictionary[i].word) == 0) {
                printf("%s is correct.\n", word);
                break;
            }
        }

        if (i == size) {
            printf("%s is not in the dictionary.\n", word);
        }

        word = strtok(NULL, ",.?!;:");
    }

    return 0;
}