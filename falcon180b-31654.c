//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: light-weight
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

struct word {
    char *word;
    int frequency;
};

struct word dictionary[MAX_WORDS];
int num_words = 0;

void load_dictionary(char *filename) {
    FILE *fp;
    char line[MAX_WORD_LENGTH + 1];
    char *word;
    int i;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error loading dictionary file\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH + 1, fp)!= NULL) {
        word = strtok(line, " \t\r\n\f\v");
        while (word!= NULL) {
            for (i = 0; i < num_words; i++) {
                if (strcmp(word, dictionary[i].word) == 0) {
                    dictionary[i].frequency++;
                    break;
                }
            }
            if (i == num_words) {
                if (num_words >= MAX_WORDS) {
                    printf("Dictionary is full\n");
                    exit(1);
                }
                strcpy(dictionary[num_words].word, word);
                dictionary[num_words].frequency = 1;
                num_words++;
            }
            word = strtok(NULL, " \t\r\n\f\v");
        }
    }

    fclose(fp);
}

int is_word(char *word) {
    int i;

    for (i = 0; i < num_words; i++) {
        if (strcmp(word, dictionary[i].word) == 0) {
            return 1;
        }
    }

    return 0;
}

void suggest_correction(char *word) {
    int i;
    int min_distance = MAX_WORD_LENGTH;
    int index = -1;

    for (i = 0; i < num_words; i++) {
        int distance = 0;
        int j;

        for (j = 0; j < strlen(word) && j < strlen(dictionary[i].word); j++) {
            if (tolower(word[j])!= tolower(dictionary[i].word[j])) {
                distance++;
            }
        }

        if (distance < min_distance) {
            min_distance = distance;
            index = i;
        }
    }

    if (index!= -1) {
        printf("Did you mean %s?\n", dictionary[index].word);
    }
}

int main(int argc, char *argv[]) {
    char input_string[MAX_WORD_LENGTH + 1];
    char *word;
    int i;

    load_dictionary("dictionary.txt");

    printf("Enter a string to check spelling:\n");
    fgets(input_string, MAX_WORD_LENGTH + 1, stdin);

    word = strtok(input_string, " \t\r\n\f\v");
    while (word!= NULL) {
        if (!is_word(word)) {
            suggest_correction(word);
        }
        word = strtok(NULL, " \t\r\n\f\v");
    }

    return 0;
}