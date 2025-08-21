//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DOCUMENTS 100
#define MAX_SENTENCE_LENGTH 256
#define MAX_SUMMARY_LENGTH 512

typedef struct {
    char sentences[MAX_DOCUMENTS][MAX_SENTENCE_LENGTH];
    int sentence_count;
} Document;

typedef struct {
    char summary[MAX_SUMMARY_LENGTH];
    int summary_length;
} Summary;

// Function to calculate term frequency in a sentence
int term_frequency(const char *sentence, const char *term) {
    int count = 0;
    const char *p = sentence;

    while ((p = strstr(p, term)) != NULL) {
        count++;
        p++; // Move pointer forward
    }
    return count;
}

// Function to create a summary of the document
Summary summarize_document(Document *doc, const char *terms[], int term_count, int threshold) {
    Summary summary;
    summary.summary[0] = '\0';
    summary.summary_length = 0;

    for (int i = 0; i < doc->sentence_count; i++) {
        int score = 0;

        // Calculate the score for the current sentence
        for (int j = 0; j < term_count; j++) {
            score += term_frequency(doc->sentences[i], terms[j]);
        }

        // If the score exceeds the threshold, add the sentence to the summary
        if (score >= threshold) {
            if (summary.summary_length + strlen(doc->sentences[i]) < MAX_SUMMARY_LENGTH) {
                strcat(summary.summary, doc->sentences[i]);
                strcat(summary.summary, " "); // Add space between sentences
                summary.summary_length += strlen(doc->sentences[i]) + 1;
            }
        }
    }

    return summary;
}

// Function to load document from a file
Document load_document(const char *filename) {
    Document doc;
    doc.sentence_count = 0;
    FILE *file = fopen(filename, "r");
    
    if (!file) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }

    while (fgets(doc.sentences[doc.sentence_count], MAX_SENTENCE_LENGTH, file) && 
           doc.sentence_count < MAX_DOCUMENTS) {
        // Remove newline character
        doc.sentences[doc.sentence_count][strcspn(doc.sentences[doc.sentence_count], "\n")] = '\0';
        doc.sentence_count++;
    }

    fclose(file);
    return doc;
}

// Function to display the summary
void display_summary(Summary *summary) {
    printf("\n--- Summary ---\n");
    printf("%s\n", summary->summary);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <filename> <threshold>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *terms[] = {"important", "noteworthy", "significant", "key", "essential"};
    int term_count = sizeof(terms) / sizeof(terms[0]);
    int threshold = atoi(argv[2]);

    Document doc = load_document(argv[1]);
    Summary summary = summarize_document(&doc, terms, term_count, threshold);
    
    display_summary(&summary);

    return EXIT_SUCCESS;
}