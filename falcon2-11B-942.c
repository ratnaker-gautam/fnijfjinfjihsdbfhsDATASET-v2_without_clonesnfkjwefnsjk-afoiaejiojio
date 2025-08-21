//Falcon2-11B DATASET v1.0 Category: Alien Language Translator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_DICT_SIZE 100

char* dictionary[MAX_DICT_SIZE];
int dict_size = 0;

void load_dictionary(char* file_name) {
    FILE* fp = fopen(file_name, "r");
    char line[MAX_WORD_LENGTH];
    char* word;
    while (fgets(line, sizeof(line), fp)) {
        word = strtok(line, " ");
        while (word!= NULL) {
            dictionary[dict_size] = (char*)malloc(sizeof(char) * (strlen(word) + 1));
            strcpy(dictionary[dict_size], word);
            dict_size++;
            word = strtok(NULL, " ");
        }
    }
    fclose(fp);
}

void print_dictionary() {
    for (int i = 0; i < dict_size; i++) {
        printf("%s -> %s\n", dictionary[i], dictionary[i]);
    }
}

int is_valid_word(char* word) {
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        if (!isalpha(word[i])) {
            return 0;
        }
    }
    return 1;
}

char* translate_word(char* word) {
    for (int i = 0; i < dict_size; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return dictionary[i];
        }
    }
    return NULL;
}

int main() {
    char sentence[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    char* translated_word;

    printf("Enter a sentence: ");
    fgets(sentence, sizeof(sentence), stdin);
    sentence[strcspn(sentence, "\n")] = 0;

    printf("Enter a word to translate: ");
    fgets(word, sizeof(word), stdin);
    word[strcspn(word, "\n")] = 0;

    translated_word = translate_word(word);
    if (translated_word!= NULL) {
        printf("%s -> %s\n", word, translated_word);
    } else {
        printf("Word not found in dictionary.\n");
    }

    return 0;
}