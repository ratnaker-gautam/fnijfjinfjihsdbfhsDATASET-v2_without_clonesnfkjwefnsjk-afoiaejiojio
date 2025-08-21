//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to summarize a text
char *summarize_text(char *text, int num_sentences) {
    // Check if the input is valid
    if (text == NULL || num_sentences <= 0) {
        return NULL;
    }

    // Tokenize the text into sentences
    char **sentences = NULL;
    int num_tokens = 0;
    char *token = strtok(text, ". ");
    while (token != NULL) {
        sentences = realloc(sentences, (num_tokens + 1) * sizeof(char *));
        sentences[num_tokens] = token;
        num_tokens++;
        token = strtok(NULL, ". ");
    }

    // Check if the number of sentences is valid
    if (num_tokens < num_sentences) {
        return NULL;
    }

    // Select the most important sentences
    int *selected_sentences = malloc(num_sentences * sizeof(int));
    for (int i = 0; i < num_sentences; i++) {
        selected_sentences[i] = -1;
    }
    for (int i = 0; i < num_tokens; i++) {
        // Calculate the sentence score
        int score = 0;
        char *sentence = sentences[i];
        char *word = strtok(sentence, " ");
        while (word != NULL) {
            if (strlen(word) >= 4) {
                score++;
            }
            word = strtok(NULL, " ");
        }

        // Find the sentence with the highest score
        int max_score = -1;
        int max_index = -1;
        for (int j = 0; j < num_sentences; j++) {
            if (selected_sentences[j] == -1 && score > max_score) {
                max_score = score;
                max_index = j;
            }
        }

        // Add the sentence to the selected list
        if (max_index != -1) {
            selected_sentences[max_index] = i;
        }
    }

    // Create the summary
    char *summary = malloc(1);
    summary[0] = '\0';
    for (int i = 0; i < num_sentences; i++) {
        int index = selected_sentences[i];
        if (index != -1) {
            char *sentence = sentences[index];
            strcat(summary, sentence);
            strcat(summary, ". ");
        }
    }

    // Free the allocated memory
    free(sentences);
    free(selected_sentences);

    // Return the summary
    return summary;
}

// Main function
int main() {
    // Get the input text
    char *text = "This is a sample text. This text is about summarizing text. Text summarization is a technique for creating a concise and informative summary of a larger text. Text summarization can be used for a variety of purposes, such as summarizing news articles, scientific papers, and meeting notes. There are many different algorithms for text summarization, each with its own advantages and disadvantages.";

    // Summarize the text
    char *summary = summarize_text(text, 2);

    // Print the summary
    printf("%s\n", summary);

    // Free the allocated memory
    free(summary);

    return 0;
}