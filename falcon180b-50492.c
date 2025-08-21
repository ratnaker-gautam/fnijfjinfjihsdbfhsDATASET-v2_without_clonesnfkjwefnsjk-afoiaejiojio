//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

struct word {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

struct word dictionary[MAX_WORDS];
int num_words = 0;

void load_dictionary() {
    FILE *dictionary_file = fopen("dictionary.txt", "r");
    if (dictionary_file == NULL) {
        printf("Error loading dictionary.\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, dictionary_file)!= NULL) {
        int i = 0;
        while (line[i]!= '\n' && line[i]!= '\0') {
            if (isalpha(line[i])) {
                line[i] = tolower(line[i]);
            }
            i++;
        }
        line[i] = '\0';

        struct word *word = &dictionary[num_words];
        strcpy(word->word, line);
        word->frequency = 1;
        num_words++;
    }

    fclose(dictionary_file);
}

int compare_words(const void *a, const void *b) {
    struct word *word1 = (struct word *)a;
    struct word *word2 = (struct word *)b;

    return strcmp(word1->word, word2->word);
}

void suggest_corrections(char *word) {
    if (num_words == 0) {
        printf("No suggestions found.\n");
        return;
    }

    qsort(dictionary, num_words, sizeof(struct word), compare_words);

    int i = 0;
    while (i < num_words && strcmp(dictionary[i].word, word)!= 0) {
        i++;
    }

    printf("Did you mean:\n");
    while (i < num_words && strcmp(dictionary[i].word, word)!= 0) {
        printf("%s\n", dictionary[i].word);
        i++;
    }
}

int main() {
    load_dictionary();

    char input[MAX_WORD_LENGTH];
    while (fgets(input, MAX_WORD_LENGTH, stdin)!= NULL) {
        int i = 0;
        while (input[i]!= '\n' && input[i]!= '\0') {
            if (isalpha(input[i])) {
                input[i] = tolower(input[i]);
            }
            i++;
        }
        input[i] = '\0';

        suggest_corrections(input);
    }

    return 0;
}