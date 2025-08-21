//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char *english;
    char *french;
} word_t;

word_t words[MAX_WORDS];
int num_words = 0;

void add_word(char *english, char *french) {
    if (num_words >= MAX_WORDS) {
        printf("Error: Too many words.\n");
        exit(1);
    }
    words[num_words].english = strdup(english);
    words[num_words].french = strdup(french);
    num_words++;
}

int main() {
    add_word("hello", "bonjour");
    add_word("world", "monde");

    char input[MAX_WORD_LENGTH];
    printf("Enter a sentence:\n");
    fgets(input, MAX_WORD_LENGTH, stdin);

    char *token = strtok(input, " ");
    while (token!= NULL) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(token, words[i].english) == 0) {
                printf("%s ", words[i].french);
                break;
            }
        }
        if (i == num_words) {
            printf("%s ", token);
        }
        token = strtok(NULL, " ");
    }
    printf("\n");

    return 0;
}