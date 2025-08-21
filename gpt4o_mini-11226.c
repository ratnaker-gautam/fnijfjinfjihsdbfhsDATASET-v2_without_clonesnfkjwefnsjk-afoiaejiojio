//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_SUMMARY_LENGTH 5

void print_welcome_message() {
    printf("🎉 Welcome to the Cheerful Text Summarizer! 🎉\n");
    printf("This program will summarize your text to keep things short and sweet!\n");
}

int count_words(const char *line) {
    int count = 0;
    char *copy = strdup(line);
    char *word = strtok(copy, " \n\t");
    while (word) {
        count++;
        word = strtok(NULL, " \n\t");
    }
    free(copy);
    return count;
}

void summarize_text(FILE *file) {
    char line[MAX_LINE_LENGTH];
    int sentence_count = 0;

    printf("\nGetting ready to summarize your text...\n");
    printf("Here's what I've gathered:\n\n");

    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);

        // Counting the number of sentences in the line
        for (char *p = line; *p != '\0'; p++) {
            if (*p == '.' || *p == '?' || *p == '!') {
                sentence_count++;
            }
        }
    }

    // Resetting the file pointer to read it again for the summary
    rewind(file);
    printf("\n🎈 Summary of the text 🎈\n");

    int summary_sentences = 0;
    while (summary_sentences < MAX_SUMMARY_LENGTH && fgets(line, sizeof(line), file)) {
        // Attempt to grab at least one sentence
        char *sentence_start = line;
        char *sentence_end = NULL;

        while ((sentence_end = strpbrk(sentence_start, ".!?")) != NULL) {
            // Print one sentence
            size_t length = sentence_end - sentence_start + 1;  // Include punctuation
            printf("%.*s\n", (int) length, sentence_start);
            sentence_start = sentence_end + 1;  // Move past the punctuation
            summary_sentences++;

            if (summary_sentences >= MAX_SUMMARY_LENGTH) {
                break;
            }
        }
    }

    if (summary_sentences == 0) {
        printf("Oops! I couldn't find any sentences to summarize. Let's try with a new text! 😊\n");
    }
}

int main() {
    print_welcome_message();

    char filename[100];
    printf("Please enter the filename of the text you want to summarize (include .txt): ");
    scanf("%99s", filename);

    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Oh no! I can't seem to open that file");
        return EXIT_FAILURE;
    }

    // Variable to store total word counts
    int total_words = 0;
    char line[MAX_LINE_LENGTH];

    // Counting words from the file
    while (fgets(line, sizeof(line), file)) {
        total_words += count_words(line);
    }

    // Displaying total word count
    printf("\n🥳 Hurray! Your file has a total of %d words! 🥳\n", total_words);
    
    // Summarizing text
    summarize_text(file);

    fclose(file);
    printf("\nThank you for using the Cheerful Text Summarizer! 🌈 Bye for now!\n");

    return EXIT_SUCCESS;
}