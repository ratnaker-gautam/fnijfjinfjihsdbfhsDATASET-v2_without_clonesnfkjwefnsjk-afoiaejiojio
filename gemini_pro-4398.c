//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCES 1000
#define MAX_WORDS 100

// Structure to store a sentence
typedef struct {
    char words[MAX_WORDS][20];
    int num_words;
} Sentence;

// Structure to store a document
typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int num_sentences;
} Document;

// Function to read a document from a file
Document read_document(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    Document document;
    document.num_sentences = 0;

    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        Sentence sentence;
        sentence.num_words = 0;

        char *word = strtok(line, " ");
        while (word != NULL) {
            strcpy(sentence.words[sentence.num_words++], word);
            word = strtok(NULL, " ");
        }

        document.sentences[document.num_sentences++] = sentence;
    }

    fclose(fp);

    return document;
}

// Function to summarize a document
Document summarize_document(Document document) {
    Document summary;
    summary.num_sentences = 0;

    for (int i = 0; i < document.num_sentences; i++) {
        Sentence sentence = document.sentences[i];

        // Check if the sentence contains any important words
        int important_words = 0;
        for (int j = 0; j < sentence.num_words; j++) {
            if (strcmp(sentence.words[j], "important") == 0) {
                important_words++;
            }
        }

        // If the sentence contains at least one important word, add it to the summary
        if (important_words > 0) {
            summary.sentences[summary.num_sentences++] = sentence;
        }
    }

    return summary;
}

// Function to print a document
void print_document(Document document) {
    for (int i = 0; i < document.num_sentences; i++) {
        Sentence sentence = document.sentences[i];

        for (int j = 0; j < sentence.num_words; j++) {
            printf("%s ", sentence.words[j]);
        }

        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    // Read the document from the file
    Document document = read_document(argv[1]);

    // Summarize the document
    Document summary = summarize_document(document);

    // Print the summary
    print_document(summary);

    return 0;
}