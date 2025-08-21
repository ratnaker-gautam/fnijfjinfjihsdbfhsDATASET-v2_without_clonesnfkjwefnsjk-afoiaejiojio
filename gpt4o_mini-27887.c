//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_SIZE 1000
#define MAX_LINE_SIZE 100

void to_lowercase(char *str) {
    while (*str) {
        *str = tolower(*str);
        str++;
    }
}

void remove_punctuation(char *str) {
    char *src = str, *dst = str;
    while (*src) {
        if (!ispunct((unsigned char)*src)) {
            *dst++ = *src;
        }
        src++;
    }
    *dst = '\0';
}

int count_words(char *text) {
    int count = 0;
    char *token = strtok(text, " ");
    while (token != NULL) {
        count++;
        token = strtok(NULL, " ");
    }
    return count;
}

void summarize_text(char *text) {
    char *lines[MAX_LINE_SIZE];
    int line_count = 0;

    char *line = strtok(text, "\n");
    while (line != NULL) {
        // Process each line
        to_lowercase(line);
        remove_punctuation(line);
        if (strlen(line) > 0) {
            lines[line_count++] = line;
        }
        line = strtok(NULL, "\n");
    }

    printf("\n--- Here's Your Summary! ---\n");
    for (int i = 0; i < line_count; i++) {
        int word_count = count_words(lines[i]);
        printf("Line %d: %d words\n", i + 1, word_count);
    }
}

int main() {
    char input_text[MAX_TEXT_SIZE];

    printf("🎉 Welcome to the Cheerful C Text Summarizer! 🎉\n\n");
    printf("Please enter your text (Press Ctrl+D to end):\n");

    // Read multiline input
    if (fgets(input_text, sizeof(input_text), stdin) == NULL) {
        fprintf(stderr, "Oops! Unable to read text. Please try again.\n");
        return EXIT_FAILURE;
    }

    // Let's slice out multiple lines of text
    char extra_line[MAX_TEXT_SIZE];
    while (fgets(extra_line, sizeof(extra_line), stdin)) {
        strcat(input_text, extra_line);
    }

    // Display the original input text
    printf("\n🎈 Original Text: 🎈\n%s\n", input_text);
    
    // Let's summarize the text
    summarize_text(input_text);

    printf("\n🌟 Thank you for using the Cheerful C Text Summarizer! Have a fantastic day! 🌟\n");
    return EXIT_SUCCESS;
}