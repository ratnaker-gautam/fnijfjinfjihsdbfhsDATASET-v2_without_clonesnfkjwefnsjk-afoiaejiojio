//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 5

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

int main() {
    FILE *input_file;
    char input_buffer[MAX_SENTENCE_LENGTH];
    Sentence sentences[MAX_SENTENCES];
    int num_sentences = 0;

    input_file = fopen("input_file.txt", "r");

    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(input_buffer, MAX_SENTENCE_LENGTH, input_file)!= NULL) {
        int i = 0;
        while (i < strlen(input_buffer)) {
            if (isspace(input_buffer[i])) {
                input_buffer[i] = '\0';
                break;
            }
            i++;
        }
        sentences[num_sentences].length = strlen(input_buffer);
        strcpy(sentences[num_sentences].sentence, input_buffer);
        num_sentences++;
    }

    fclose(input_file);

    int max_sentence_length = 0;
    for (int i = 0; i < num_sentences; i++) {
        if (sentences[i].length > max_sentence_length) {
            max_sentence_length = sentences[i].length;
        }
    }

    int num_summarized_sentences = 0;
    for (int i = 0; i < num_sentences; i++) {
        if (sentences[i].length >= MIN_SENTENCE_LENGTH) {
            printf("%s\n", sentences[i].sentence);
            num_summarized_sentences++;
        }
        if (num_summarized_sentences >= max_sentence_length * 2) {
            break;
        }
    }

    return 0;
}