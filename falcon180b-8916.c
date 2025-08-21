//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char *english;
    char *cat;
} Word;

int main() {
    FILE *input_file, *output_file;
    Word words[MAX_WORDS];
    int num_words = 0;
    char line[MAX_WORD_LENGTH];

    // Open input file
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    // Read words from input file
    while (fgets(line, MAX_WORD_LENGTH, input_file)!= NULL) {
        if (num_words >= MAX_WORDS) {
            printf("Error: Too many words.\n");
            fclose(input_file);
            fclose(output_file);
            return 1;
        }
        words[num_words].english = strdup(line);
        words[num_words].cat = NULL;
        num_words++;
    }

    // Translate words
    for (int i = 0; i < num_words; i++) {
        if (strcmp(words[i].english, "hello") == 0) {
            words[i].cat = "mewo";
        } else if (strcmp(words[i].english, "world") == 0) {
            words[i].cat = "wurld";
        } else {
            words[i].cat = "unknown";
        }
    }

    // Open output file
    output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        fclose(input_file);
        return 1;
    }

    // Write translated words to output file
    for (int i = 0; i < num_words; i++) {
        fprintf(output_file, "%s -> %s\n", words[i].english, words[i].cat);
    }

    // Close files
    fclose(input_file);
    fclose(output_file);

    return 0;
}