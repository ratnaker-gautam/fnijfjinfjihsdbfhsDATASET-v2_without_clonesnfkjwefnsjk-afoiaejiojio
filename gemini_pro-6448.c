//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a sentence.
#define MAX_SENTENCE_LENGTH 100

// Define the maximum number of sentences in a paragraph.
#define MAX_PARAGRAPH_LENGTH 10

// Define the maximum number of paragraphs in a text.
#define MAX_TEXT_LENGTH 10

// Define the structure of a sentence.
typedef struct sentence {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} sentence_t;

// Define the structure of a paragraph.
typedef struct paragraph {
    sentence_t sentences[MAX_PARAGRAPH_LENGTH];
    int num_sentences;
} paragraph_t;

// Define the structure of a text.
typedef struct text {
    paragraph_t paragraphs[MAX_TEXT_LENGTH];
    int num_paragraphs;
} text_t;

// Define the function to read a text from a file.
text_t *read_text(char *filename) {
    // Open the file.
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return NULL;
    }

    // Create a new text.
    text_t *text = malloc(sizeof(text_t));
    if (text == NULL) {
        fclose(file);
        return NULL;
    }

    // Read the text.
    int num_paragraphs = 0;
    while (fgets(text->paragraphs[num_paragraphs].sentences[0].text, MAX_SENTENCE_LENGTH, file) != NULL) {
        // Get the length of the sentence.
        text->paragraphs[num_paragraphs].sentences[0].length = strlen(text->paragraphs[num_paragraphs].sentences[0].text);

        // Get the number of sentences in the paragraph.
        int num_sentences = 1;
        while (fgets(text->paragraphs[num_paragraphs].sentences[num_sentences].text, MAX_SENTENCE_LENGTH, file) != NULL) {
            // Get the length of the sentence.
            text->paragraphs[num_paragraphs].sentences[num_sentences].length = strlen(text->paragraphs[num_paragraphs].sentences[num_sentences].text);

            // Increment the number of sentences.
            num_sentences++;
        }

        // Set the number of sentences in the paragraph.
        text->paragraphs[num_paragraphs].num_sentences = num_sentences;

        // Increment the number of paragraphs.
        num_paragraphs++;
    }

    // Set the number of paragraphs in the text.
    text->num_paragraphs = num_paragraphs;

    // Close the file.
    fclose(file);

    // Return the text.
    return text;
}

// Define the function to summarize a text.
char *summarize_text(text_t *text) {
    // Create a new summary.
    char *summary = malloc(1000);
    if (summary == NULL) {
        return NULL;
    }

    // Summarize the text.
    int num_sentences = 0;
    for (int i = 0; i < text->num_paragraphs; i++) {
        for (int j = 0; j < text->paragraphs[i].num_sentences; j++) {
            // Get the sentence.
            char *sentence = text->paragraphs[i].sentences[j].text;

            // Tokenize the sentence.
            char *tokens[100];
            int num_tokens = 0;
            char *token = strtok(sentence, " ");
            while (token != NULL) {
                tokens[num_tokens++] = token;
                token = strtok(NULL, " ");
            }

            // Get the important words.
            char *important_words[10];
            int num_important_words = 0;
            for (int k = 0; k < num_tokens; k++) {
                if (strlen(tokens[k]) > 3) {
                    important_words[num_important_words++] = tokens[k];
                }
            }

            // Add the important words to the summary.
            for (int k = 0; k < num_important_words; k++) {
                strcat(summary, important_words[k]);
                strcat(summary, " ");
            }

            // Increment the number of sentences.
            num_sentences++;
        }
    }

    // Return the summary.
    return summary;
}

// Define the main function.
int main(int argc, char **argv) {
    // Check the number of arguments.
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Read the text.
    text_t *text = read_text(argv[1]);
    if (text == NULL) {
        printf("Error reading text.\n");
        return 1;
    }

    // Summarize the text.
    char *summary = summarize_text(text);
    if (summary == NULL) {
        printf("Error summarizing text.\n");
        return 1;
    }

    // Print the summary.
    printf("Summary: %s\n", summary);

    // Free the memory.
    free(text);
    free(summary);

    return 0;
}