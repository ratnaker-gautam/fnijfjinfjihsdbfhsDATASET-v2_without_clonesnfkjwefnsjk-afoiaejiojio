//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Maximum length of a sentence
#define MAX_SENTENCE_LENGTH 256

// Maximum number of sentences in a paragraph
#define MAX_PARAGRAPH_LENGTH 1024

// Structure to represent a sentence
typedef struct sentence {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} sentence_t;

// Structure to represent a paragraph
typedef struct paragraph {
    sentence_t sentences[MAX_PARAGRAPH_LENGTH];
    int num_sentences;
} paragraph_t;

// Structure to represent a text
typedef struct text {
    paragraph_t paragraphs[MAX_PARAGRAPH_LENGTH];
    int num_paragraphs;
} text_t;

// Function to read a text from a file
text_t* read_text(char* filename) {
    FILE *fp;
    text_t *text;
    char buffer[MAX_SENTENCE_LENGTH];

    // Allocate memory for the text
    text = malloc(sizeof(text_t));
    if (text == NULL) {
        return NULL;
    }

    // Open the file
    fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    // Read the text
    while (fgets(buffer, MAX_SENTENCE_LENGTH, fp) != NULL) {
        // Remove trailing newline character
        buffer[strlen(buffer) - 1] = '\0';

        // Add the sentence to the text
        add_sentence(text, buffer);
    }

    // Close the file
    fclose(fp);

    return text;
}

// Function to add a sentence to a text
void add_sentence(text_t *text, char *sentence) {
    // Allocate memory for the sentence
    sentence_t *new_sentence = malloc(sizeof(sentence_t));
    if (new_sentence == NULL) {
        return;
    }

    // Copy the sentence text
    strcpy(new_sentence->text, sentence);

    // Set the sentence length
    new_sentence->length = strlen(sentence);

    // Add the sentence to the text
    text->paragraphs[text->num_paragraphs].sentences[text->paragraphs[text->num_paragraphs].num_sentences] = *new_sentence;
    text->paragraphs[text->num_paragraphs].num_sentences++;

    // Check if we need to create a new paragraph
    if (text->paragraphs[text->num_paragraphs].num_sentences >= MAX_PARAGRAPH_LENGTH) {
        text->num_paragraphs++;
    }
}

// Function to summarize a text
text_t* summarize_text(text_t *text) {
    text_t *summary;
    int num_sentences;
    int i, j;

    // Allocate memory for the summary
    summary = malloc(sizeof(text_t));
    if (summary == NULL) {
        return NULL;
    }

    // Calculate the number of sentences in the summary
    num_sentences = text->num_paragraphs / 2;

    // Add the first sentence of each paragraph to the summary
    for (i = 0; i < num_sentences; i++) {
        add_sentence(summary, text->paragraphs[i].sentences[0].text);
    }

    // Add the last sentence of each paragraph to the summary
    for (i = text->num_paragraphs - 1; i >= num_sentences; i--) {
        add_sentence(summary, text->paragraphs[i].sentences[text->paragraphs[i].num_sentences - 1].text);
    }

    // Return the summary
    return summary;
}

// Function to write a text to a file
void write_text(char* filename, text_t *text) {
    FILE *fp;
    int i, j;

    // Open the file
    fp = fopen(filename, "w");
    if (fp == NULL) {
        return;
    }

    // Write the text
    for (i = 0; i < text->num_paragraphs; i++) {
        for (j = 0; j < text->paragraphs[i].num_sentences; j++) {
            fprintf(fp, "%s\n", text->paragraphs[i].sentences[j].text);
        }
    }

    // Close the file
    fclose(fp);
}

// Main function
int main(int argc, char **argv) {
    text_t *text;
    text_t *summary;

    // Check if the user specified a filename
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Read the text from the file
    text = read_text(argv[1]);
    if (text == NULL) {
        printf("Could not read text from file.\n");
        return EXIT_FAILURE;
    }

    // Summarize the text
    summary = summarize_text(text);
    if (summary == NULL) {
        printf("Could not summarize text.\n");
        return EXIT_FAILURE;
    }

    // Write the summary to a file
    write_text("summary.txt", summary);

    // Free the memory allocated for the text and summary
    free(text);
    free(summary);

    return EXIT_SUCCESS;
}