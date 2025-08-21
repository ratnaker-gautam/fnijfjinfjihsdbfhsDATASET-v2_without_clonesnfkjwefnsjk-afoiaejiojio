//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 100
#define MIN_SENTENCE_LENGTH 5

struct sentence {
    char text[MAX_SENTENCE_LENGTH];
    int length;
};

int main() {
    FILE *input_file;
    char input_buffer[MAX_SENTENCE_LENGTH];
    struct sentence sentences[MAX_SENTENCES];
    int num_sentences = 0;

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(input_buffer, MAX_SENTENCE_LENGTH, input_file)!= NULL) {
        int i = 0;
        while (input_buffer[i]!= '\n') {
            if (i >= MAX_SENTENCE_LENGTH - 1) {
                break;
            }
            if (input_buffer[i] == '.' || input_buffer[i] == '!' || input_buffer[i] == '?') {
                input_buffer[i] = '\0';
                break;
            }
            i++;
        }
        sentences[num_sentences].length = i;
        strncpy(sentences[num_sentences].text, input_buffer, MAX_SENTENCE_LENGTH);
        num_sentences++;
    }

    fclose(input_file);

    // Sort sentences by length
    for (int i = 0; i < num_sentences - 1; i++) {
        for (int j = i + 1; j < num_sentences; j++) {
            if (sentences[i].length > sentences[j].length) {
                struct sentence temp = sentences[i];
                sentences[i] = sentences[j];
                sentences[j] = temp;
            }
        }
    }

    // Print summary
    int total_words = 0;
    for (int i = 0; i < num_sentences && total_words < MAX_SENTENCE_LENGTH; i++) {
        printf("%s ", sentences[i].text);
        total_words += sentences[i].length;
    }

    return 0;
}