//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 1024
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 5

typedef struct {
    char *text;
    int length;
} Sentence;

int main(int argc, char **argv) {
    FILE *input_file;
    char *input_text = NULL;
    size_t input_size = 0;
    Sentence sentences[MAX_SENTENCES];
    int num_sentences = 0;
    int i;

    // Open input file
    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        fprintf(stderr, "Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    // Read input text into memory
    input_text = malloc(MAX_SENTENCE_LENGTH);
    if (input_text == NULL) {
        fprintf(stderr, "Error: could not allocate memory\n");
        fclose(input_file);
        return 1;
    }
    input_size = fread(input_text, 1, MAX_SENTENCE_LENGTH, input_file);
    if (ferror(input_file)) {
        fprintf(stderr, "Error: could not read from file '%s'\n", argv[1]);
        free(input_text);
        fclose(input_file);
        return 1;
    }
    fclose(input_file);

    // Split input text into sentences
    char *sentence_start = input_text;
    while (num_sentences < MAX_SENTENCES && *sentence_start!= '\0') {
        char *sentence_end = strchr(sentence_start, '.');
        if (sentence_end == NULL) {
            sentence_end = strchr(sentence_start, '!');
            if (sentence_end == NULL) {
                sentence_end = strchr(sentence_start, '?');
                if (sentence_end == NULL) {
                    sentence_end = input_text + input_size - 1;
                }
            }
        }
        if (sentence_end - sentence_start >= MIN_SENTENCE_LENGTH) {
            sentences[num_sentences].text = sentence_start;
            sentences[num_sentences].length = sentence_end - sentence_start;
            num_sentences++;
            sentence_start = sentence_end + 1;
        } else {
            sentence_start = sentence_end + 1;
        }
    }

    // Print summary
    printf("Summary:\n");
    for (i = 0; i < num_sentences; i++) {
        printf("%s\n", sentences[i].text);
    }

    free(input_text);
    return 0;
}