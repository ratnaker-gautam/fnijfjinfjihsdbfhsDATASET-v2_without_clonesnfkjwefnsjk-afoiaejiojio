//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCES 100
#define MAX_WORDS 100
#define MAX_SUMMARY_LENGTH 1000

// Structure to represent a sentence
typedef struct {
    char words[MAX_WORDS][20];
    int num_words;
} Sentence;

// Structure to represent the document
typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int num_sentences;
} Document;

// Function to read the document from a file
Document read_document(char *filename) {
    Document doc;
    doc.num_sentences = 0;

    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        // Split the line into words
        char *words[MAX_WORDS];
        int num_words = 0;
        char *word = strtok(line, " ");
        while (word != NULL) {
            words[num_words++] = word;
            word = strtok(NULL, " ");
        }

        // Create a new sentence and add it to the document
        Sentence sentence;
        sentence.num_words = num_words;
        for (int i = 0; i < num_words; i++) {
            strcpy(sentence.words[i], words[i]);
        }
        doc.sentences[doc.num_sentences++] = sentence;
    }

    fclose(fp);

    return doc;
}

// Function to summarize the document
char *summarize_document(Document doc) {
    // Calculate the importance of each sentence
    double sentence_importance[MAX_SENTENCES];
    for (int i = 0; i < doc.num_sentences; i++) {
        sentence_importance[i] = 0;
        for (int j = 0; j < doc.sentences[i].num_words; j++) {
            // Give more weight to keywords
            if (strcmp(doc.sentences[i].words[j], "the") == 0 ||
                strcmp(doc.sentences[i].words[j], "of") == 0 ||
                strcmp(doc.sentences[i].words[j], "and") == 0 ||
                strcmp(doc.sentences[i].words[j], "a") == 0 ||
                strcmp(doc.sentences[i].words[j], "an") == 0) {
                sentence_importance[i] += 0.1;
            } else {
                sentence_importance[i] += 1;
            }
        }
        sentence_importance[i] /= doc.sentences[i].num_words;
    }

    // Sort the sentences by importance
    for (int i = 0; i < doc.num_sentences - 1; i++) {
        for (int j = i + 1; j < doc.num_sentences; j++) {
            if (sentence_importance[i] < sentence_importance[j]) {
                double temp = sentence_importance[i];
                sentence_importance[i] = sentence_importance[j];
                sentence_importance[j] = temp;

                Sentence temp_sentence = doc.sentences[i];
                doc.sentences[i] = doc.sentences[j];
                doc.sentences[j] = temp_sentence;
            }
        }
    }

    // Create the summary
    char *summary = malloc(MAX_SUMMARY_LENGTH);
    summary[0] = '\0';
    int summary_length = 0;
    for (int i = 0; i < doc.num_sentences; i++) {
        // Add the sentence to the summary if it fits
        if (summary_length + strlen(doc.sentences[i].words[0]) + 1 < MAX_SUMMARY_LENGTH) {
            strcat(summary, doc.sentences[i].words[0]);
            strcat(summary, " ");
            summary_length += strlen(doc.sentences[i].words[0]) + 1;
        } else {
            break;
        }
    }

    return summary;
}

// Function to print the document summary
void print_summary(char *summary) {
    printf("Summary: %s\n", summary);
}

int main() {
    // Read the document from a file
    Document doc = read_document("document.txt");

    // Summarize the document
    char *summary = summarize_document(doc);

    // Print the document summary
    print_summary(summary);

    // Free the memory allocated for the summary
    free(summary);

    return 0;
}