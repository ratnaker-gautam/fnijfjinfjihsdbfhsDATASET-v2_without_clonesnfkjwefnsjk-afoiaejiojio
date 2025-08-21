//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 10

typedef struct {
    char *english;
    char *cat;
} Word;

Word words[MAX_WORDS];
int num_words = 0;

void add_word(char *english, char *cat) {
    if (num_words >= MAX_WORDS) {
        printf("Error: Too many words.\n");
        exit(1);
    }
    words[num_words] = (Word) {
       .english = strdup(english),
       .cat = strdup(cat)
    };
    num_words++;
}

int main() {
    add_word("hello", "meow");
    add_word("world", "purr");
    add_word("how", "meow");
    add_word("are", "meow");
    add_word("you", "purr");

    char input[MAX_WORD_LENGTH + 1];
    printf("Enter a sentence in English:\n");
    fgets(input, MAX_WORD_LENGTH + 1, stdin);

    char *token = strtok(input, " ");
    while (token!= NULL) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(token, words[i].english) == 0) {
                printf("%s ", words[i].cat);
                break;
            }
        }
        if (i == num_words) {
            printf("Unknown word: %s\n", token);
        }
        token = strtok(NULL, " ");
    }

    printf("\n");

    return 0;
}