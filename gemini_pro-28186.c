//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCES 100
#define MAX_WORDS 100

// Structure to represent a sentence
typedef struct {
    char *words[MAX_WORDS];
    int num_words;
} Sentence;

// Structure to represent a text
typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int num_sentences;
} Text;

// Function to create a new sentence
Sentence *new_sentence() {
    Sentence *sentence = malloc(sizeof(Sentence));
    sentence->num_words = 0;
    return sentence;
}

// Function to add a word to a sentence
void add_word_to_sentence(Sentence *sentence, char *word) {
    sentence->words[sentence->num_words++] = strdup(word);
}

// Function to create a new text
Text *new_text() {
    Text *text = malloc(sizeof(Text));
    text->num_sentences = 0;
    return text;
}

// Function to add a sentence to a text
void add_sentence_to_text(Text *text, Sentence *sentence) {
    text->sentences[text->num_sentences++] = *sentence;
}

// Function to summarize a text
Text *summarize_text(Text *text) {
    Text *summary = new_text();

    // Iterate over all the sentences in the text
    for (int i = 0; i < text->num_sentences; i++) {
        Sentence *sentence = &text->sentences[i];
        // Check if the sentence is relevant
        // Add every second sentence to the summary
        if (i % 2 == 0) {
            add_sentence_to_text(summary, sentence);
        }
    }

    return summary;
}

// Function to print a text
void print_text(Text *text) {
    // Iterate over all the sentences in the text
    for (int i = 0; i < text->num_sentences; i++) {
        Sentence *sentence = &text->sentences[i];
        // Iterate over all the words in the sentence
        for (int j = 0; j < sentence->num_words; j++) {
            printf("%s ", sentence->words[j]);
        }
        printf("\n");
    }
}

int main() {
    // Create a new text
    Text *text = new_text();

    // Add some sentences to the text
    add_sentence_to_text(text, new_sentence("This is a text with multiple sentences."));
    add_sentence_to_text(text, new_sentence("This is a very repetitive and redundant text."));
    add_sentence_to_text(text, new_sentence("This is a further sentence for testing purposes."));
    add_sentence_to_text(text, new_sentence("This is another sentence to add to the text."));
    add_sentence_to_text(text, new_sentence("And finally, this is the last sentence."));

    // Print the original text
    printf("Original Text:\n");
    print_text(text);

    // Summarize the text
    Text *summary = summarize_text(text);

    // Print the summarized text
    printf("\nSummary:\n");
    print_text(summary);

    return 0;
}