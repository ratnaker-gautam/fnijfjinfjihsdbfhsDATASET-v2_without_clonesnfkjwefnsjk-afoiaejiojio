//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct {
    char *english;
    char *cat;
} word_t;

int main() {
    FILE *dict;
    word_t words[MAX_WORDS];
    int num_words = 0;
    char line[1024];
    char *token;

    // Open dictionary file
    dict = fopen("dictionary.txt", "r");
    if (dict == NULL) {
        fprintf(stderr, "Error: could not open dictionary file.\n");
        return 1;
    }

    // Read words from dictionary
    while (fgets(line, sizeof(line), dict)!= NULL) {
        token = strtok(line, " ");
        if (token == NULL)
            continue;
        words[num_words].english = strdup(token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            fprintf(stderr, "Warning: missing Cat translation for '%s'.\n", words[num_words].english);
            continue;
        }
        words[num_words].cat = strdup(token);
        num_words++;
        if (num_words >= MAX_WORDS) {
            fprintf(stderr, "Warning: dictionary truncated at %d words.\n", MAX_WORDS);
            break;
        }
    }

    // Close dictionary file
    fclose(dict);

    // Main translation loop
    char input[1024];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        input[strcspn(input, "\n")] = '\0'; // Remove newline character
        token = strtok(input, " ");
        while (token!= NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(token, words[i].english) == 0) {
                    printf("%s ", words[i].cat);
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

    return 0;
}