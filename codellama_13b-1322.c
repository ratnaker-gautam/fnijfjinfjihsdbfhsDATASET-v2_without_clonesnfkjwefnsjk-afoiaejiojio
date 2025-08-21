//Code Llama-13B DATASET v1.0 Category: Text Summarizer ; Style: single-threaded
#include <stdio.h>
#include <string.h>

#define MAX_SENTENCES 100
#define MAX_WORDS 100
#define MAX_CHARS 1000

int main() {
    char text[MAX_CHARS];
    char sentences[MAX_SENTENCES][MAX_WORDS];
    int num_sentences = 0;
    int num_words = 0;
    int i, j;

    // Read text from stdin
    fgets(text, MAX_CHARS, stdin);

    // Tokenize text into sentences
    char *token = strtok(text, ".");
    while (token != NULL) {
        strcpy(sentences[num_sentences], token);
        num_sentences++;
        token = strtok(NULL, ".");
    }

    // Count number of words in each sentence
    for (i = 0; i < num_sentences; i++) {
        char *word = strtok(sentences[i], " ");
        while (word != NULL) {
            num_words++;
            word = strtok(NULL, " ");
        }
    }

    // Summarize text
    for (i = 0; i < num_sentences; i++) {
        char *word = strtok(sentences[i], " ");
        while (word != NULL) {
            if (num_words <= 5) {
                printf("%s ", word);
            } else {
                break;
            }
            word = strtok(NULL, " ");
        }
        printf("\n");
    }

    return 0;
}