//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to hold each sentence and its respective score
typedef struct {
    char *sentence;
    float score;
} Sentence;

// Function prototypes
void extract_sentences(char *text, Sentence **sentences, int *count);
float calculate_score(char *sentence);
void summarize_text(Sentence *sentences, int count, int summary_length);
void free_memory(Sentence *sentences, int count);

int main() {
    char text[] = "Natural language processing (NLP) is a field of artificial intelligence. "
                  "It focuses on the interaction between computers and humans through natural language. "
                  "NLP involves applying algorithms to identify and extract the natural language rules. "
                  "This enables the computer to understand the human language in a valuable way. "
                  "Additionally, NLP powers various applications such as chatbots and translation services.";

    Sentence *sentences = NULL;
    int sentence_count = 0;
    
    extract_sentences(text, &sentences, &sentence_count);
    if (sentence_count == 0) {
        printf("No sentences extracted.\n");
        return 1;
    }

    printf("Original Text:\n%s\n\n", text);
    printf("Summary:\n");
    summarize_text(sentences, sentence_count, 2);

    free_memory(sentences, sentence_count);
    return 0;
}

void extract_sentences(char *text, Sentence **sentences, int *count) {
    char *token;
    const char delim[] = ".!?";

    // Allocate initial memory for sentences
    *sentences = (Sentence *)malloc(sizeof(Sentence) * 100);
    if (*sentences == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(1);
    }

    token = strtok(text, delim);
    while (token != NULL) {
        // Create a new sentence entry
        (*sentences)[*count].sentence = (char *)malloc(strlen(token) + 1);
        if ((*sentences)[*count].sentence == NULL) {
            fprintf(stderr, "Memory allocation failed.\n");
            exit(1);
        }
        strcpy((*sentences)[*count].sentence, token);

        // Calculate and store the score for the sentence
        (*sentences)[*count].score = calculate_score(token);

        (*count)++;
        token = strtok(NULL, delim);
    }
}

float calculate_score(char *sentence) {
    // A simple scoring algorithm based on the number of words
    int word_count = 0;
    char *token = strtok(sentence, " ");
    
    while (token != NULL) {
        word_count++;
        token = strtok(NULL, " ");
    }
    return (float)word_count; // Return number of words as score
}

void summarize_text(Sentence *sentences, int count, int summary_length) {
    // Sort the sentences based on their score in descending order
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (sentences[j].score < sentences[j + 1].score) {
                Sentence temp = sentences[j];
                sentences[j] = sentences[j + 1];
                sentences[j + 1] = temp;
            }
        }
    }

    // Print the top sentences based on the requested summary length
    for (int i = 0; i < summary_length && i < count; i++) {
        printf("%s. ", sentences[i].sentence);
    }
    printf("\n");
}

void free_memory(Sentence *sentences, int count) {
    for (int i = 0; i < count; i++) {
        free(sentences[i].sentence);
    }
    free(sentences);
}