//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_PARAGRAPHS 100

void strip_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

int extract_paragraphs(const char *filename, char paragraphs[MAX_PARAGRAPHS][MAX_LINE_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        return -1;
    }

    char line[MAX_LINE_LENGTH];
    int paragraph_count = 0;
    int in_paragraph = 0;

    while (fgets(line, sizeof(line), file)) {
        strip_newline(line);

        if (strstr(line, "<p>") != NULL) {
            in_paragraph = 1; // We are now in a paragraph
            strcpy(paragraphs[paragraph_count], line + 3); // Skip `<p>`
            paragraph_count++;
        } else if (strstr(line, "</p>") != NULL) {
            in_paragraph = 0; // End of paragraph
        } else if (in_paragraph) {
            // If we're in a paragraph, accumulate the lines
            strcat(paragraphs[paragraph_count - 1], " "); // Adding space to separate lines
            strcat(paragraphs[paragraph_count - 1], line);
        }

        if (paragraph_count >= MAX_PARAGRAPHS) {
            break;
        }
    }

    fclose(file);
    return paragraph_count;
}

void print_paragraphs(char paragraphs[MAX_PARAGRAPHS][MAX_LINE_LENGTH], int count) {
    printf("Extracted Paragraphs:\n");
    for (int i = 0; i < count; i++) {
        printf("%s\n", paragraphs[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <htmlfile>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char paragraphs[MAX_PARAGRAPHS][MAX_LINE_LENGTH];
    int paragraph_count = extract_paragraphs(argv[1], paragraphs);

    if (paragraph_count >= 0) {
        print_paragraphs(paragraphs, paragraph_count);
    } else {
        fprintf(stderr, "Error processing the HTML file.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}