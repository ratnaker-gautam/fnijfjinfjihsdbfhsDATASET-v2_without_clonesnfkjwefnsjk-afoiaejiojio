//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *input_file;
    char line[100];
    char word[MAX_WORD_LENGTH];
    int i, j, k, word_count;
    struct word words[MAX_WORDS];

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    for (i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
    }

    while (fgets(line, sizeof(line), input_file)!= NULL) {
        j = 0;
        while (line[j]!= '\0') {
            if (isalpha(line[j])) { // Check if character is a letter
                k = 0;
                while (isalpha(line[j]) && k < MAX_WORD_LENGTH) {
                    word[k] = tolower(line[j]);
                    j++;
                    k++;
                }
                word[k] = '\0';
                for (k = 0; k < MAX_WORDS; k++) {
                    if (strcmp(word, words[k].word) == 0) {
                        words[k].count++;
                        break;
                    }
                }
                if (k == MAX_WORDS) {
                    for (k = 0; k < MAX_WORDS; k++) {
                        if (words[k].count == 0) {
                            strcpy(words[k].word, word);
                            words[k].count = 1;
                            break;
                        }
                    }
                }
            }
            j++;
        }
    }

    fclose(input_file);

    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}