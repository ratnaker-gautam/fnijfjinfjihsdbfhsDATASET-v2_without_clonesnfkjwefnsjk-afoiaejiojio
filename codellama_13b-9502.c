//Code Llama-13B DATASET v1.0 Category: Text Summarizer ; Style: high level of detail
#include <stdio.h>
#include <string.h>

#define MAX_SENTENCES 100
#define MAX_WORD_LEN 100

struct Sentence {
    char text[MAX_WORD_LEN];
    int word_count;
    int start_index;
    int end_index;
};

int main() {
    // Read the input text
    char input_text[10000];
    fgets(input_text, 10000, stdin);

    // Tokenize the input text
    char* token = strtok(input_text, " ");
    int word_count = 0;
    int sentence_count = 0;
    struct Sentence sentences[MAX_SENTENCES];
    while (token != NULL) {
        // Check if the token is a sentence
        if (is_sentence(token)) {
            // If so, store the sentence
            sentences[sentence_count].start_index = word_count;
            sentences[sentence_count].end_index = word_count + strlen(token);
            strcpy(sentences[sentence_count].text, token);
            sentence_count++;
        }

        // Increment the word count
        word_count++;

        // Get the next token
        token = strtok(NULL, " ");
    }

    // Print the summary
    for (int i = 0; i < sentence_count; i++) {
        printf("%s\n", sentences[i].text);
    }

    return 0;
}

int is_sentence(char* text) {
    // Check if the text ends with a period
    if (text[strlen(text) - 1] == '.') {
        return 1;
    }
    return 0;
}