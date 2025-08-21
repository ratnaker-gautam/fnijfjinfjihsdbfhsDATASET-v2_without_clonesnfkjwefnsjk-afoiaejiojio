//Falcon2-11B DATASET v1.0 Category: Spell checking ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <malloc.h>

#define MAX_WORD_LEN 50
#define MAX_WORDS 100

char* get_word(char* sentence) {
    char* word = strtok(sentence, " ");
    while (word!= NULL) {
        word = strtok(NULL, " ");
    }
    return word;
}

int is_alpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

int is_word(char* word) {
    int i;
    for (i = 0; i < strlen(word); i++) {
        if (!is_alpha(word[i])) {
            return 0;
        }
    }
    return 1;
}

int main() {
    char sentence[MAX_WORD_LEN];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_WORD_LEN, stdin);
    char* word = get_word(sentence);
    int num_words = 0;
    char* words[MAX_WORDS];
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        words[i] = NULL;
    }
    while (word!= NULL) {
        if (is_word(word)) {
            words[num_words] = strdup(word);
            num_words++;
        }
        word = strtok(NULL, " ");
    }
    if (num_words == 0) {
        printf("The sentence is not in English.\n");
        return 1;
    }
    int num_errors = 0;
    for (i = 0; i < num_words; i++) {
        char* word = words[i];
        char* corrected_word = NULL;
        int len = strlen(word);
        int j;
        for (j = 0; j < len; j++) {
            if (tolower(word[j])!= tolower(word[j + 1])) {
                corrected_word = realloc(corrected_word, len + 1);
                corrected_word[j] = toupper(word[j]);
                corrected_word[j + 1] = toupper(word[j + 1]);
            } else {
                corrected_word = realloc(corrected_word, len + 1);
                corrected_word[j] = tolower(word[j]);
            }
        }
        if (corrected_word!= NULL) {
            printf("%s --> %s\n", word, corrected_word);
            num_errors++;
            free(word);
            word = corrected_word;
        } else {
            printf("%s\n", word);
        }
    }
    if (num_errors == 0) {
        printf("No spelling errors found.\n");
    } else {
        printf("%d spelling errors found.\n", num_errors);
    }
    return 0;
}