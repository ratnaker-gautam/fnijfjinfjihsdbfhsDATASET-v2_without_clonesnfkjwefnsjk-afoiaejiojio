//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

struct word dictionary[MAX_WORDS];
int num_words = 0;

void load_dictionary(char* filename) {
    FILE* fp;
    char line[MAX_WORD_LENGTH];
    char* word;
    int i;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open dictionary file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            i = 0;
            while (isalpha(word[i]) && i < MAX_WORD_LENGTH) {
                dictionary[num_words].word[i] = tolower(word[i]);
                i++;
            }
            dictionary[num_words].word[i] = '\0';
            dictionary[num_words].count = 1;
            num_words++;
            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(fp);
}

int compare_words(const void* a, const void* b) {
    const struct word* word1 = (const struct word*)a;
    const struct word* word2 = (const struct word*)b;

    return strcmp(word1->word, word2->word);
}

void spell_check(char* text) {
    int i, j, k;
    char word[MAX_WORD_LENGTH];
    int found_match = 0;

    for (i = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            word[0] = tolower(text[i]);
            word[1] = '\0';

            qsort(dictionary, num_words, sizeof(struct word), compare_words);

            found_match = 0;
            for (j = 0; j < num_words; j++) {
                k = 0;
                while (dictionary[j].word[k] == word[0] && k < strlen(dictionary[j].word)) {
                    k++;
                }
                if (k == strlen(dictionary[j].word)) {
                    found_match = 1;
                    break;
                }
            }

            if (!found_match) {
                printf("Possible spelling mistake: %s\n", word);
            }
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        exit(1);
    }

    load_dictionary(argv[1]);
    spell_check(argv[2]);

    return 0;
}