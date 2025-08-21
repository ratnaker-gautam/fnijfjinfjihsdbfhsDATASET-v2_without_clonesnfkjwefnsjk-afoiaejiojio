//Falcon2-11B DATASET v1.0 Category: HTML beautifier ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Helper function to print a line
void printLine(const char* str) {
    printf("%s\n", str);
}

// Helper function to print an HTML tag
void printTag(const char* tag, const char* str) {
    printf("<%s>%s</%s>\n", tag, str, tag);
}

// Function to beautify HTML
void beautifyHTML(const char* html) {
    // Separate the HTML into lines
    char* lines[100];
    int numLines = 0;
    char* line = strtok(html, "\n");
    while (line!= NULL) {
        lines[numLines++] = line;
        line = strtok(NULL, "\n");
    }
    
    // Sort the lines based on their length
    for (int i = 0; i < numLines - 1; i++) {
        for (int j = i + 1; j < numLines; j++) {
            if (strlen(lines[i]) < strlen(lines[j])) {
                char* temp = lines[i];
                lines[i] = lines[j];
                lines[j] = temp;
            }
        }
    }
    
    // Print the lines
    for (int i = 0; i < numLines; i++) {
        if (i == 0 || strcmp(lines[i], lines[i - 1])!= 0) {
            printTag("html", lines[i]);
        } else {
            printLine(lines[i]);
        }
    }
    
    // Print the closing tag
    printTag("html", "</html>");
}

int main() {
    // Test the beautifyHTML function
    const char* html = "<!DOCTYPE html>\n<html>\n<head>\n<title>My Page</title>\n</head>\n<body>\n<h1>Hello, World!</h1>\n</body>\n</html>";
    beautifyHTML(html);
    
    return 0;
}