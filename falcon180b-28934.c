//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: detailed
#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>
#include<stdbool.h>

#define MAX_LENGTH 1000
#define DICTIONARY_FILE "dictionary.txt"
#define WORDS_PER_LINE 100

struct word_t {
    char word[MAX_LENGTH];
    bool is_correct;
};

struct word_t read_words_from_file(FILE* fp) {
    struct word_t words = {0};
    char line[WORDS_PER_LINE * MAX_LENGTH];
    char* token;
    int count = 0;

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ",.?!;:\"'");
        while (token!= NULL) {
            strcpy(words.word, token);
            words.is_correct = true;
            count++;
            if (count == WORDS_PER_LINE) {
                break;
            }
            token = strtok(NULL, ",.?!;:\"'");
        }
    }

    return words;
}

void correct_word(char* word, int length) {
    char* corrected_word = calloc(length + 1, sizeof(char));
    int i, j;

    for (i = 0, j = 0; i < length; i++) {
        if (isalpha(word[i])) {
            corrected_word[j++] = toupper(word[i]);
        }
    }

    printf("Did you mean %s?\n", corrected_word);
}

int main() {
    FILE* fp;
    char word[MAX_LENGTH];
    struct word_t dictionary;

    fp = fopen(DICTIONARY_FILE, "r");
    if (fp == NULL) {
        printf("Error: could not open dictionary file.\n");
        return 1;
    }

    dictionary = read_words_from_file(fp);
    fclose(fp);

    printf("Enter a word to check:\n");
    scanf("%s", word);

    if (dictionary.is_correct) {
        printf("The word '%s' is correct.\n", word);
    } else {
        correct_word(word, strlen(word));
    }

    return 0;
}