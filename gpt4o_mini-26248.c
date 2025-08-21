//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_SUMMARY_LENGTH 300

void printSurpriseMessage() {
    const char *messages[] = {
        "🎉 Wow! Let's crunch some text! 🎉",
        "🌟 Summarization Magic is about to happen! 🌟",
        "🚀 Hold on tight! Here comes the summary! 🚀",
        "✨ Abracadabra! Let's reveal the essence! ✨"
    };
    int randomIndex = rand() % 4;
    printf("%s\n", messages[randomIndex]);
}

char* summarizeText(const char *text) {
    static char summary[MAX_SUMMARY_LENGTH];
    int wordCount = 0;
    int sentenceCount = 0;
    int index = 0;

    // Simple summarization by counting words and sentences
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] == ' ' || text[i] == '\n') {
            wordCount++;
        } else if (text[i] == '.' || text[i] == '!' || text[i] == '?') {
            sentenceCount++;
        }
        
        // Adding a character to the summary for the first few words and sentences
        if (wordCount <= 30 && text[i] != '\n' && index < MAX_SUMMARY_LENGTH - 1) {
            summary[index++] = text[i];
        } else if (sentenceCount >= 3) {
            break;
        }
    }

    // Adding ellipses to indicate a continuation
    if (index < MAX_SUMMARY_LENGTH - 1) {
        summary[index++] = '.';
        summary[index++] = '.';
        summary[index++] = '.';
    }
    summary[index] = '\0';

    return summary;
}

void readTextFromFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("😱 Oops! Could not open the file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char text[MAX_TEXT_LENGTH];
    fread(text, sizeof(char), MAX_TEXT_LENGTH, file);
    fclose(file);

    printSurpriseMessage();
    char *summary = summarizeText(text);
    printf("📝 Summary: %s\n", summary);
}

int main(int argc, char *argv[]) {
    // Check if the user provided a filename
    if (argc < 2) {
        printf("❗ Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Randomizing for surprise messages
    srand(time(NULL));

    // Read text and generate summary
    readTextFromFile(argv[1]);

    return EXIT_SUCCESS;
}