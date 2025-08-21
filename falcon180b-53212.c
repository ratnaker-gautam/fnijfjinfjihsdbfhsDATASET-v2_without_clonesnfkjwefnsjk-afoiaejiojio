//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 10000
#define MIN_SENTENCE_LENGTH 5

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

int main() {
    FILE *input_file;
    FILE *output_file;
    Sentence sentences[MAX_SENTENCES];
    int num_sentences = 0;
    char line[MAX_SENTENCE_LENGTH];
    char *token;

    // Open input file
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Read sentences from input file
    while (fgets(line, MAX_SENTENCE_LENGTH, input_file)!= NULL) {
        sentences[num_sentences].length = strlen(line);
        strcpy(sentences[num_sentences].text, line);
        num_sentences++;
    }

    // Close input file
    fclose(input_file);

    // Sort sentences by length
    for (int i = 0; i < num_sentences - 1; i++) {
        for (int j = i + 1; j < num_sentences; j++) {
            if (sentences[i].length > sentences[j].length) {
                Sentence temp = sentences[i];
                sentences[i] = sentences[j];
                sentences[j] = temp;
            }
        }
    }

    // Open output file
    output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        exit(1);
    }

    // Write summary to output file
    int total_summary_length = 0;
    for (int i = 0; i < num_sentences; i++) {
        if (sentences[i].length >= MIN_SENTENCE_LENGTH) {
            total_summary_length += sentences[i].length;
        }
    }
    int max_summary_length = total_summary_length / num_sentences;
    int current_summary_length = 0;
    for (int i = 0; i < num_sentences; i++) {
        if (sentences[i].length >= MIN_SENTENCE_LENGTH) {
            if (current_summary_length + sentences[i].length <= max_summary_length) {
                fprintf(output_file, "%s ", sentences[i].text);
                current_summary_length += sentences[i].length;
            }
        }
    }

    // Close output file
    fclose(output_file);

    return 0;
}