//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000
#define MAX_LINE 80

// Define a structure to hold the line information
typedef struct {
    int line_number;
    char *text;
} Line;

// Function to compare two lines based on their line numbers
int compare_lines(const void *a, const void *b) {
    const Line *line1 = (const Line *)a;
    const Line *line2 = (const Line *)b;

    if (line1->line_number < line2->line_number) {
        return -1;
    } else if (line1->line_number > line2->line_number) {
        return 1;
    } else {
        return 0;
    }
}

int main(int argc, char **argv) {
    // Open the file for reading
    FILE *file = fopen("example.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    // Count the number of lines in the file
    int num_lines = 0;
    char line[MAX_LINE];
    while (fgets(line, MAX_LINE, file)!= NULL) {
        num_lines++;
    }

    // Allocate memory for the lines
    Line *lines = (Line *)malloc(num_lines * sizeof(Line));

    // Read the lines into memory
    rewind(file);
    int i = 0;
    while (fgets(line, MAX_LINE, file)!= NULL) {
        lines[i].line_number = i + 1;
        lines[i].text = strdup(line);
        i++;
    }

    // Sort the lines by line number
    qsort(lines, num_lines, sizeof(Line), compare_lines);

    // Prompt the user for a search term
    char search_term[MAX_LINE];
    printf("Enter a search term: ");
    fgets(search_term, MAX_LINE, stdin);

    // Search for the term in the lines
    int found = 0;
    for (i = 0; i < num_lines; i++) {
        if (strstr(lines[i].text, search_term)!= NULL) {
            printf("Line %d: %s\n", lines[i].line_number, lines[i].text);
            found = 1;
        }
    }

    // Free the memory
    for (i = 0; i < num_lines; i++) {
        free(lines[i].text);
    }
    free(lines);

    // Close the file
    fclose(file);

    if (!found) {
        printf("Search term not found.\n");
    }

    return 0;
}