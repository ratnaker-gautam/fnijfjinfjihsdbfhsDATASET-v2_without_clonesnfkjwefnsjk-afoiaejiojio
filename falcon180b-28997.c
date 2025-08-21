//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 5

typedef struct sentence {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} sentence_t;

int main(int argc, char *argv[]) {
    FILE *input_file;
    sentence_t sentences[MAX_SENTENCES];
    int num_sentences = 0;
    char buffer[MAX_SENTENCE_LENGTH];

    // Open input file
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    // Read sentences from input file
    while (fgets(buffer, MAX_SENTENCE_LENGTH, input_file)!= NULL) {
        if (strlen(buffer) >= MIN_SENTENCE_LENGTH) {
            strcpy(sentences[num_sentences].text, buffer);
            sentences[num_sentences].length = strlen(buffer);
            num_sentences++;
        }
    }

    // Close input file
    fclose(input_file);

    // Sort sentences by length
    for (int i = 0; i < num_sentences - 1; i++) {
        for (int j = i + 1; j < num_sentences; j++) {
            if (sentences[i].length > sentences[j].length) {
                strcpy(sentences[i].text, sentences[j].text);
                sentences[i].length = sentences[j].length;
                strcpy(sentences[j].text, buffer);
                sentences[j].length = strlen(buffer);
            }
        }
    }

    // Print summary
    printf("Summary:\n");
    for (int i = 0; i < num_sentences && i < 10; i++) {
        printf("%s (%d words)\n", sentences[i].text, sentences[i].length);
    }

    return 0;
}