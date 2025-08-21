//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER 1024
#define INDENT_SIZE 4

// This program is like a spa day for your HTML!
// It gives your messy code a little makeover.
// Come along, let's beautify!

void addIndentation(char *buffer, int *pos, int indentLevel) {
    for (int i = 0; i < indentLevel; i++) {
        buffer[(*pos)++] = ' ';
        buffer[(*pos)++] = ' ';
        buffer[(*pos)++] = ' ';
        buffer[(*pos)++] = ' ';
    }
}

void beautifyHTML(const char *input, char *output) {
    int pos = 0;
    int indentLevel = 0;

    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] == '<' && input[i + 1] != '/') {
            // Opening tag, let's add some indentation love
            addIndentation(output, &pos, indentLevel);
            while (input[i] != '>') {
                output[pos++] = input[i++];
            }
            output[pos++] = input[i];  // Add '>'
            indentLevel++;  // Increase the love level
        } else if (input[i] == '<' && input[i + 1] == '/') {
            // Closing tag, let's make it a gentle exit
            indentLevel--;  // They gotta go!
            addIndentation(output, &pos, indentLevel);
            while (input[i] != '>') {
                output[pos++] = input[i++];
            }
            output[pos++] = input[i];  // Add '>'
        } else if (input[i] == '\n') {
            // New line, no worries
            output[pos++] = '\n'; 
        } else {
            // Normal characters, we love them too!
            output[pos++] = input[i];
        }
    }
    output[pos] = '\0';  // Finish the beautiful masterpiece
}

int main() {
    char input[MAX_BUFFER], output[MAX_BUFFER];
    
    printf("Welcome to the HTML Beautifier! 🌟\n");
    printf("Let's make your HTML look fabulous! 💅\n");

    printf("Please enter your HTML code (press Ctrl+D to finish):\n");

    // Now we read the messy HTML code
    // Can you hear the angels singing? Because I'm sure you can!
    size_t inputLength = 0;
    while (fgets(input + inputLength, MAX_BUFFER - inputLength, stdin)) {
        inputLength += strlen(input + inputLength);
        // Let's make sure we leave some room for the next batch...
    }

    // Time to transform that beast into a beauty!
    beautifyHTML(input, output);
    
    printf("\nHere is your beautified HTML code! 🎉🎊\n");
    printf("%s\n", output);
    
    printf("Beauty takes time, and so does your food! 🍕\n");
    printf("Thanks for using our beautifier, and may your HTML always be tidy! 🌈\n");
    
    return 0;
}