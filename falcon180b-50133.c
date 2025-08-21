//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000

typedef struct {
    char *english;
    char *alien;
} word_t;

word_t words[MAX_WORDS];
int num_words = 0;

void add_word(char *english, char *alien) {
    if (num_words >= MAX_WORDS) {
        printf("Error: Too many words.\n");
        exit(1);
    }
    words[num_words].english = strdup(english);
    words[num_words].alien = strdup(alien);
    num_words++;
}

void translate_sentence(char *sentence) {
    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(token, words[i].english) == 0) {
                printf("%s ", words[i].alien);
                break;
            }
        }
        if (i == num_words) {
            printf("%s ", token);
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
}

int main() {
    add_word("hello", "krr'tak");
    add_word("world", "xal'krr");
    add_word("how", "t'krr");
    add_word("are", "t'krr");
    add_word("you", "xal'krr");

    char input[1000];
    printf("Enter a sentence to translate:\n");
    fgets(input, sizeof(input), stdin);
    translate_sentence(input);

    return 0;
}