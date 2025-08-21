//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 20

char words[MAX_WORDS][MAX_WORD_LEN];
int num_words = 0;

void add_word(char* word) {
    if (num_words >= MAX_WORDS) {
        printf("Error: Too many words.\n");
        return;
    }
    strcpy(words[num_words], word);
    num_words++;
}

int is_word(char* word) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(word, words[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int main() {
    char input[100];
    char word[MAX_WORD_LEN];
    int i, j;

    printf("Enter a sentence (up to 100 characters):\n");
    fgets(input, 100, stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character

    i = 0;
    while (i < strlen(input)) {
        if (isalpha(input[i])) {
            word[0] = input[i];
            j = 1;
            while (isalnum(input[i + j])) {
                word[j] = input[i + j];
                j++;
            }
            word[j] = '\0';
            add_word(word);
        }
        i++;
    }

    printf("Alien translation:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");

    return 0;
}