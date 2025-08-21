//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 20
#define MAX_DICTIONARY_SIZE 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} DictionaryEntry;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    char line[1000];
    DictionaryEntry dictionary[MAX_DICTIONARY_SIZE];
    int dictionarySize = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        int i;
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                char word[MAX_WORD_LENGTH];
                int j = 0;
                while (isalpha(line[i])) {
                    word[j++] = tolower(line[i]);
                    i++;
                }
                word[j] = '\0';

                int found = 0;
                for (int k = 0; k < dictionarySize; k++) {
                    if (strcmp(dictionary[k].word, word) == 0) {
                        dictionary[k].frequency++;
                        found = 1;
                        break;
                    }
                }

                if (!found) {
                    if (dictionarySize >= MAX_DICTIONARY_SIZE) {
                        printf("Dictionary is full, cannot add more words.\n");
                        break;
                    }
                    strcpy(dictionary[dictionarySize].word, word);
                    dictionary[dictionarySize].frequency = 1;
                    dictionarySize++;
                }
            }
        }
    }

    fclose(file);

    printf("Dictionary:\n");
    for (int i = 0; i < dictionarySize; i++) {
        printf("%s: %d\n", dictionary[i].word, dictionary[i].frequency);
    }

    return 0;
}