//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 5

struct Sentence {
    char text[MAX_SENTENCE_LENGTH];
    int length;
};

int main() {
    char input_text[1000000];
    int num_sentences = 0;
    struct Sentence sentences[MAX_SENTENCES];

    // Read input text
    printf("Enter input text: ");
    fgets(input_text, sizeof(input_text), stdin);

    // Tokenize input text into sentences
    char *token = strtok(input_text, ".");
    while (token!= NULL) {
        int sentence_length = strlen(token);
        if (sentence_length >= MIN_SENTENCE_LENGTH) {
            strcpy(sentences[num_sentences].text, token);
            sentences[num_sentences].length = sentence_length;
            num_sentences++;
        }
        token = strtok(NULL, ".");
    }

    // Sort sentences by length
    for (int i = 0; i < num_sentences - 1; i++) {
        for (int j = i + 1; j < num_sentences; j++) {
            if (sentences[i].length > sentences[j].length) {
                struct Sentence temp = sentences[i];
                sentences[i] = sentences[j];
                sentences[j] = temp;
            }
        }
    }

    // Print summary
    int total_length = 0;
    for (int i = 0; i < num_sentences && total_length < MAX_SENTENCE_LENGTH * 3; i++) {
        printf("%s ", sentences[i].text);
        total_length += sentences[i].length;
    }
    printf("\n");

    return 0;
}