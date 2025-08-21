//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct word {
    char english[MAX_WORD_LENGTH];
    char cat[MAX_WORD_LENGTH];
} word_t;

word_t words[MAX_WORDS];
int num_words = 0;

void load_words(char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char* token = strtok(line, " ");
        if (token == NULL)
            continue;

        strcpy(words[num_words].english, token);
        strcpy(words[num_words].cat, "");
        num_words++;
    }

    fclose(fp);
}

void save_words(char* filename) {
    FILE* fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error: could not open file '%s' for writing\n", filename);
        exit(1);
    }

    for (int i = 0; i < num_words; i++) {
        fprintf(fp, "%s %s\n", words[i].english, words[i].cat);
    }

    fclose(fp);
}

void add_word(char* english, char* cat) {
    strcpy(words[num_words].english, english);
    strcpy(words[num_words].cat, cat);
    num_words++;
}

void translate_sentence(char* sentence) {
    char* token = strtok(sentence, " ");
    while (token!= NULL) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(token, words[i].english) == 0) {
                printf("%s ", words[i].cat);
                break;
            }
        }

        if (i == num_words) {
            printf("unknown word: %s ", token);
        }

        token = strtok(NULL, " ");
    }

    printf("\n");
}

int main() {
    load_words("words.txt");

    char sentence[MAX_WORD_LENGTH * 10];
    printf("Enter a sentence to translate:\n");
    fgets(sentence, sizeof(sentence), stdin);

    translate_sentence(sentence);

    save_words("words.txt");

    return 0;
}