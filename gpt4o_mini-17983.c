//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The Great Word Count Wizard
#define BUFFER_SIZE 1024 // Buffer size for each line of text

// Funky emojis representing word counts
#define HAPPY_EMOJI "😊"
#define SAD_EMOJI "😢"
#define CONFUSED_EMOJI "😵"

// Function Prototypes
void countWordsInLine(const char *line, int *wordCount);
void displayHappyMessage(int totalWords);
void displaySadMessage(int totalWords);
void displayConfusedMessage(int totalWords);

int main() {
    FILE *file;
    char *filename = "input.txt"; // Divine input file
    char buffer[BUFFER_SIZE]; // Buffer for reading lines
    int totalWords = 0; // Total words counted

    // Attempt to open the file (Will it succeed? Is it feeling lucky?)
    file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Oops! Can't find the magical file: %s. "
                "Maybe it's hiding? 👀\n", filename);
        return 1; // Exit with a dramatic flair
    }

    // Read each line until we reach the end of the scroll
    while (fgets(buffer, BUFFER_SIZE, file) != NULL) {
        int wordCountInLine = 0; // Reset word count for this line
        countWordsInLine(buffer, &wordCountInLine);
        totalWords += wordCountInLine; // Cumulatively add words
    }

    // Close the file with a respectful bow
    fclose(file);

    // Let the audience know the total word count
    printf("🎉 Congratulations! You found a total of %d magical words! 🎉\n", totalWords);

    // Display messages based on total word counts with emotions
    if (totalWords > 1000) {
        displayHappyMessage(totalWords);
    } else if (totalWords < 100) {
        displaySadMessage(totalWords);
    } else {
        displayConfusedMessage(totalWords);
    }

    return 0; // Exit gracefully, like a magician ending a show
}

// Function to count words in a line
void countWordsInLine(const char *line, int *wordCount) {
    int inWord = 0; // Flag to track when we're inside a word
    while (*line) { // Until the end of the line
        if (*line == ' ' || *line == '\n' || *line == '\t') {
            if (inWord) { // If we just left a word
                (*wordCount)++;
                inWord = 0; // Reset to not in a word
            }
        } else { // If it's not whitespace
            inWord = 1; // We're now in a word!
        }
        line++; // Move to the next character
    }
    if (inWord) {
        (*wordCount)++; // Count the last word if it ends without whitespace
    }
}

// Function to display a happy message with emoji
void displayHappyMessage(int totalWords) {
    printf("🎈 🎊 Wow! You have blessed us with %d fabulous words! %s\n",
           totalWords, HAPPY_EMOJI);
    printf("Keep it up, word wizard! 🧙‍♂️\n");
}

// Function to display a sad message with emoji
void displaySadMessage(int totalWords) {
    printf("😢 Oh no! Just %d lonely words found. Let's cheer them up! %s\n",
           totalWords, SAD_EMOJI);
    printf("Maybe write a little more? 🤔\n");
}

// Function to display a confused message with emoji
void displayConfusedMessage(int totalWords) {
    printf("😵 A mysterious count of %d words! Are you a sorcerer of words or a trickster? %s\n",
           totalWords, CONFUSED_EMOJI);
    printf("No one knows! 🙈\n");
}