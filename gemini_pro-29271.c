//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the sentiment dictionary
struct sentiment_dict {
    char *word;
    int sentiment;
};

// Create the sentiment dictionary
struct sentiment_dict dictionary[] = {
    {"bad", -1},
    {"good", 1},
    {"excellent", 2},
    {"terrible", -2},
    {"amazing", 3},
    {"horrible", -3},
    {"great", 2},
    {"awful", -2},
    {"wonderful", 3},
    {"dreadful", -3}
};

// Get the sentiment of a word
int get_sentiment(char *word) {
    for (int i = 0; i < sizeof(dictionary) / sizeof(struct sentiment_dict); i++) {
        if (strcmp(word, dictionary[i].word) == 0) {
            return dictionary[i].sentiment;
        }
    }

    // If the word is not in the dictionary, return 0
    return 0;
}

// Get the sentiment of a sentence
int get_sentence_sentiment(char *sentence) {
    // Tokenize the sentence
    char *tokens[100];
    int num_tokens = 0;
    char *token = strtok(sentence, " ");
    while (token != NULL) {
        tokens[num_tokens++] = token;
        token = strtok(NULL, " ");
    }

    // Get the sentiment of each token
    int sentiments[100];
    for (int i = 0; i < num_tokens; i++) {
        sentiments[i] = get_sentiment(tokens[i]);
    }

    // Calculate the average sentiment
    int average_sentiment = 0;
    for (int i = 0; i < num_tokens; i++) {
        average_sentiment += sentiments[i];
    }
    average_sentiment /= num_tokens;

    // Return the average sentiment
    return average_sentiment;
}

// Get the sentiment of a paragraph
int get_paragraph_sentiment(char *paragraph) {
    // Tokenize the paragraph into sentences
    char *sentences[100];
    int num_sentences = 0;
    char *sentence = strtok(paragraph, ".");
    while (sentence != NULL) {
        sentences[num_sentences++] = sentence;
        sentence = strtok(NULL, ".");
    }

    // Get the sentiment of each sentence
    int sentiments[100];
    for (int i = 0; i < num_sentences; i++) {
        sentiments[i] = get_sentence_sentiment(sentences[i]);
    }

    // Calculate the average sentiment
    int average_sentiment = 0;
    for (int i = 0; i < num_sentences; i++) {
        average_sentiment += sentiments[i];
    }
    average_sentiment /= num_sentences;

    // Return the average sentiment
    return average_sentiment;
}

// Get the sentiment of a document
int get_document_sentiment(char *document) {
    // Tokenize the document into paragraphs
    char *paragraphs[100];
    int num_paragraphs = 0;
    char *paragraph = strtok(document, "\n");
    while (paragraph != NULL) {
        paragraphs[num_paragraphs++] = paragraph;
        paragraph = strtok(NULL, "\n");
    }

    // Get the sentiment of each paragraph
    int sentiments[100];
    for (int i = 0; i < num_paragraphs; i++) {
        sentiments[i] = get_paragraph_sentiment(paragraphs[i]);
    }

    // Calculate the average sentiment
    int average_sentiment = 0;
    for (int i = 0; i < num_paragraphs; i++) {
        average_sentiment += sentiments[i];
    }
    average_sentiment /= num_paragraphs;

    // Return the average sentiment
    return average_sentiment;
}

int main() {
    // Get the input document
    char *document = "This is a great document. It is well-written and informative. I highly recommend it.";

    // Get the sentiment of the document
    int sentiment = get_document_sentiment(document);

    // Print the sentiment
    printf("The sentiment of the document is: %d\n", sentiment);

    return 0;
}