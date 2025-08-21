//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT_SIZE 10

void printFunnyMessage(const char *message) {
    printf("\n=== Beep Boop! ===\n");
    printf("%s\n", message);
    printf("=== Bloop Blop! ===\n\n");
}

void beautifyLine(char *line, int indentLevel) {
    // Start with indent spaces
    for (int i = 0; i < indentLevel; i++) {
        printf("    "); // Adding 4 spaces for each indent level
    }

    // Assume a rule: if the line starts with '{', increase indent level
    if (line[0] == '{') {
        printf("%s", line);
        printf("\n"); // Next line for a little more fun
        indentLevel++;
    } else if (line[0] == '}') {
        indentLevel--;
        printf("%s", line);
        printf("\n"); // Gotta keep it spiffy after a closing brace
        return; // No extra indentation needed
    } else {
        printf("%s", line);
        printf("\n");
    }
    
    // If we've beautified a line with a code description
    if (line[0] != '}' && line[0] != '{') {
        printFunnyMessage("Oh look! We made code beautiful!");
    }
}

void beautifyHTMLFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Sorry, can't find your file!");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int indentLevel = 0; // Let's keep track of how deep we go into indentation.

    while (fgets(line, sizeof(line), file)) {
        // Strip new lines and pesky extra spaces
        line[strcspn(line, "\n")] = 0;

        // Decide what to do with our line
        beautifyLine(line, indentLevel);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    printFunnyMessage("Welcome to the Totally Not Boring HTML Beautifier!");

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <html_file.html>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    beautifyHTMLFile(argv[1]);

    printFunnyMessage("All done! Your HTML is now fabulously formatted!");
    return 0;
}