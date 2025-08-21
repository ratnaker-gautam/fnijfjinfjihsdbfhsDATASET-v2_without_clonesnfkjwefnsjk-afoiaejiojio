//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct {
    char *english;
    char *cat;
} word_t;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[1024];
    int num_words = 0;
    word_t words[MAX_WORDS];

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Too many words.\n");
                return 1;
            }

            word_t *w = &words[num_words++];
            w->english = strdup(token);
            w->cat = NULL;

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printf("Entering translation mode...\n");

    char input[1024];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        char *token = strtok(input, ",.?!;:");
        while (token!= NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(token, words[i].english) == 0) {
                    printf("%s -> %s\n", token, words[i].cat);
                    break;
                }
            }

            if (i == num_words) {
                printf("Unknown word: %s\n", token);
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    return 0;
}