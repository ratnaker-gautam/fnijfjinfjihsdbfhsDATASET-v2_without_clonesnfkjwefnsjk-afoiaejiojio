//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_SUMMARY_LENGTH 100

int main(int argc, char *argv[])
{
    if (argc < 2) {
        printf("Usage: %s <text file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the text file
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening text file");
        return EXIT_FAILURE;
    }

    // Read the text file into a buffer
    char *buffer = malloc(MAX_LINE_LENGTH);
    if (buffer == NULL) {
        perror("Error allocating memory for buffer");
        fclose(fp);
        return EXIT_FAILURE;
    }

    int buffer_size = 0;
    while (fgets(buffer, MAX_LINE_LENGTH, fp) != NULL) {
        buffer_size += strlen(buffer);
    }

    // Close the text file
    fclose(fp);

    // Tokenize the text file into sentences
    char **sentences = malloc(sizeof(char *) * buffer_size);
    if (sentences == NULL) {
        perror("Error allocating memory for sentences");
        free(buffer);
        return EXIT_FAILURE;
    }

    int num_sentences = 0;
    char *sentence = strtok(buffer, ".");
    while (sentence != NULL) {
        sentences[num_sentences++] = strdup(sentence);
        sentence = strtok(NULL, ".");
    }

    // Summarize the text file
    char *summary = malloc(MAX_SUMMARY_LENGTH);
    if (summary == NULL) {
        perror("Error allocating memory for summary");
        free(buffer);
        free(sentences);
        return EXIT_FAILURE;
    }

    int summary_length = 0;
    for (int i = 0; i < num_sentences; i++) {
        if (summary_length + strlen(sentences[i]) + 2 < MAX_SUMMARY_LENGTH) {
            strcat(summary, sentences[i]);
            strcat(summary, " ");
            summary_length += strlen(sentences[i]) + 1;
        } else {
            break;
        }
    }

    // Print the summary
    printf("%s\n", summary);

    // Free the allocated memory
    free(buffer);
    for (int i = 0; i < num_sentences; i++) {
        free(sentences[i]);
    }
    free(sentences);
    free(summary);

    return EXIT_SUCCESS;
}