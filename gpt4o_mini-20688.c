//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

void beautify_line(char *line) {
    char *p = line;
    int indent_level = 0;
    int in_string = 0;

    // Loop through each character in the line 
    while (*p) {
        // If we encounter a string delimiter
        if (*p == '\"') {
            in_string = !in_string; // Toggle the in-string flag
        }

        if (!in_string) {
            // Increment indent level for opening braces
            if (*p == '{') {
                indent_level++;
                printf("\n%*s%s", indent_level * 4, "", "{");
            } 
            // Decrement indent level for closing braces
            else if (*p == '}') {
                indent_level--;
                printf("\n%*s%s", indent_level * 4, "", "}");
            } 
            // If it's a normal character
            else {
                putchar(*p);
            }
        } else {
            putchar(*p); // Print characters inside strings directly
        }
        p++;
    }
    putchar('\n'); // End the line with a new line
}

void beautify_html(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    
    // The beginning of a whimsical safari through text
    printf("Embarking on a journey through the labyrinth of HTML...\n");

    while (fgets(line, sizeof(line), file)) {
        beautify_line(line);
    }

    printf("The voyage has ended, the beauty revealed!\n");
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename.html>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Sparkling the imagination with a twinkling starry night
    printf("Grasp your gilded quill, for the transformation begins!\n");

    beautify_html(argv[1]);

    // The enchanting tale concludes beneath a crescent moon 
    return EXIT_SUCCESS;
}