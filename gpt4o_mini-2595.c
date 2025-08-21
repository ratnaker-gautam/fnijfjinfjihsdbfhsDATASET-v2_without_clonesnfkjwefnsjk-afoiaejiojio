//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LINE_LENGTH 256

typedef struct {
    char *line;
} Line;

typedef struct {
    Line lines[MAX_LINES];
    int count;
} Document;

void initialize_document(Document *doc) {
    doc->count = 0;
}

void add_line(Document *doc, const char *text) {
    if (doc->count < MAX_LINES) {
        doc->lines[doc->count].line = malloc(strlen(text) + 1);
        strcpy(doc->lines[doc->count].line, text);
        doc->count++;
    } else {
        fprintf(stderr, "Document is full, cannot add more lines.\n");
    }
}

void free_document(Document *doc) {
    for (int i = 0; i < doc->count; i++) {
        free(doc->lines[i].line);
    }
}

void summarize_document(Document *doc, int word_limit) {
    char summary[MAX_LINE_LENGTH * MAX_LINES] = "";
    int total_words = 0;

    for (int i = 0; i < doc->count; i++) {
        int word_count = 0;
        const char *line = doc->lines[i].line;

        if (total_words >= word_limit) {
            break;
        }

        // Count words in the current line
        const char *token = strtok(strdup(line), " \n");
        while (token != NULL) {
            if (total_words < word_limit) {
                strcat(summary, token);
                strcat(summary, " ");
                total_words++;
            }
            token = strtok(NULL, " \n");
        }
    }

    printf("Summary:\n%s\n", summary);
}

void read_document(Document *doc) {
    char buffer[MAX_LINE_LENGTH];
    printf("Enter text for the document (type 'END' to finish):\n");

    while (1) {
        fgets(buffer, sizeof(buffer), stdin);
        if (strncmp(buffer, "END", 3) == 0) {
            break;
        }
        add_line(doc, buffer);
    }
}

int main() {
    Document doc;
    initialize_document(&doc);

    read_document(&doc);
    
    int word_limit;
    printf("Enter the word limit for the summary: ");
    scanf("%d", &word_limit);
    
    summarize_document(&doc, word_limit);
    
    free_document(&doc);
    
    return 0;
}