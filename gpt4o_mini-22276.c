//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 100
#define MAX_LINE_LENGTH 256

typedef struct {
    char *lines[MAX_LINES];
    int line_count;
} Document;

void initialize_document(Document *doc) {
    doc->line_count = 0;
}

void add_line(Document *doc, const char *line) {
    if (doc->line_count < MAX_LINES && line) {
        doc->lines[doc->line_count] = malloc(strlen(line) + 1);
        if (doc->lines[doc->line_count]) {
            strcpy(doc->lines[doc->line_count], line);
            doc->line_count++;
        } else {
            fprintf(stderr, "Memory allocation failed\n");
        }
    } else {
        fprintf(stderr, "Document is full or line is NULL\n");
    }
}

void free_document(Document *doc) {
    for (int i = 0; i < doc->line_count; i++) {
        free(doc->lines[i]);
    }
}

int is_significant(char *word) {
    const char *stop_words[] = {"the", "is", "at", "which", "on", "and", "a", "to"};
    for (int i = 0; i < 8; i++) {
        if (strcasecmp(word, stop_words[i]) == 0) {
            return 0;
        }
    }
    return 1;
}

void summarize_document(Document *doc) {
    char summary[1024] = {0};
    int summary_length = 0;

    for (int i = 0; i < doc->line_count; i++) {
        char *line = doc->lines[i];
        char *word = strtok(line, " ");
        while (word != NULL) {
            if (is_significant(word)) {
                int word_length = strlen(word);
                if (summary_length + word_length + 1 < sizeof(summary)) {
                    if (summary_length > 0) {
                        strcat(summary, " ");
                        summary_length++;
                    }
                    strcat(summary, word);
                    summary_length += word_length;
                }
            }
            word = strtok(NULL, " ");
        }
    }

    printf("** Summary of Document **\n");
    printf("%s\n", summary);
}

int main() {
    Document doc;
    initialize_document(&doc);
    char line[MAX_LINE_LENGTH];

    printf("Enter your document lines (type 'END' to finish):\n");
    while (1) {
        fgets(line, sizeof(line), stdin);
        // Remove the newline character from the input
        line[strcspn(line, "\n")] = 0;

        if (strcmp(line, "END") == 0) {
            break;
        }

        add_line(&doc, line);
    }

    summarize_document(&doc);
    free_document(&doc);

    return 0;
}