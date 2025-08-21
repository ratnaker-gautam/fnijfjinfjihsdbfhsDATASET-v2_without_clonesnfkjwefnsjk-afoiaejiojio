//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct {
    char *english;
    char *cat;
} word_t;

word_t words[MAX_WORDS];
int num_words = 0;

void add_word(char *english, char *cat) {
    if (num_words >= MAX_WORDS) {
        printf("Error: Too many words.\n");
        return;
    }
    words[num_words].english = strdup(english);
    words[num_words].cat = strdup(cat);
    num_words++;
}

int main() {
    add_word("hello", "meow");
    add_word("world", "purr");

    char *input = "hello world";
    char *output = malloc(strlen(input) + 1);
    int output_len = 0;

    char *word = strtok(input, " ");
    while (word!= NULL) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(word, words[i].english) == 0) {
                strcat(output, words[i].cat);
                output_len += strlen(words[i].cat);
                break;
            }
        }
        if (i == num_words) {
            strcat(output, word);
            output_len += strlen(word);
        }
        word = strtok(NULL, " ");
    }

    printf("%s\n", output);
    free(output);

    return 0;
}