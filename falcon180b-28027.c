//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a line in the e-book
#define MAX_LINE_LENGTH 100

// Define the maximum number of lines in the e-book
#define MAX_NUM_LINES 1000

// Define the structure for each line in the e-book
typedef struct {
    char text[MAX_LINE_LENGTH];
    int length;
} EBookLine;

// Define the structure for the e-book
typedef struct {
    EBookLine lines[MAX_NUM_LINES];
    int numLines;
} EBook;

// Function to initialize an e-book with empty lines
void initEBook(EBook* ebook) {
    ebook->numLines = 0;
    for (int i = 0; i < MAX_NUM_LINES; i++) {
        ebook->lines[i].length = 0;
        ebook->lines[i].text[0] = '\0';
    }
}

// Function to add a line to the e-book
void addLineToEBook(EBook* ebook, char* text) {
    if (ebook->numLines >= MAX_NUM_LINES) {
        printf("Error: E-book is full.\n");
        return;
    }

    int length = strlen(text);
    if (length > MAX_LINE_LENGTH) {
        printf("Error: Line is too long.\n");
        return;
    }

    strcpy(ebook->lines[ebook->numLines].text, text);
    ebook->lines[ebook->numLines].length = length;
    ebook->numLines++;
}

// Function to print the e-book
void printEBook(EBook* ebook) {
    for (int i = 0; i < ebook->numLines; i++) {
        printf("%s\n", ebook->lines[i].text);
    }
}

// Main function
int main() {
    EBook ebook;
    initEBook(&ebook);

    addLineToEBook(&ebook, "The quick brown fox jumps over the lazy dog.");
    addLineToEBook(&ebook, "Pack my box with five dozen liquor jugs.");

    printEBook(&ebook);

    return 0;
}