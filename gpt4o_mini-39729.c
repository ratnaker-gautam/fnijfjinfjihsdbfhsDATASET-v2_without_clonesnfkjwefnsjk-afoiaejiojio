//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINES 100
#define MAX_LINE_LENGTH 256

void displayPoem(char lines[MAX_LINES][MAX_LINE_LENGTH], int lineCount);
void mergeLines(char* dest, char* src1, char* src2);
void createSonnet(char line1[], char line2[], char *sonnet);
void appendLine(char *poem, const char *line);
void displayMessage(const char *message);

int main() {
    char romeo[MAX_LINE_LENGTH] = "But, soft! What light through yonder window breaks?";
    char juliet[MAX_LINE_LENGTH] = "O Romeo, Romeo! Wherefore art thou Romeo?";
    
    char lines[MAX_LINES][MAX_LINE_LENGTH];
    int lineCount = 0;

    // Initialize the lines of the poem
    strcpy(lines[lineCount++], romeo);
    strcpy(lines[lineCount++], juliet);
    strcpy(lines[lineCount++], "Parting is such sweet sorrow.");
    strcpy(lines[lineCount++], "Good night, good night! Parting is such sweet sorrow.");
    strcpy(lines[lineCount++], "A rose by any other name would smell as sweet.");
    
    // Display the original poem
    displayMessage("The Original Poem:");
    displayPoem(lines, lineCount);
    
    // Merging lines into a duet
    char duet[MAX_LINE_LENGTH * 2];
    mergeLines(duet, romeo, juliet);
    
    // Display the duet made by Romeo and Juliet
    displayMessage("\nA Duet Between Romeo and Juliet:");
    printf("%s\n", duet);
    
    // Create a sonnet
    char sonnet[MAX_LINE_LENGTH * 4];
    createSonnet(romeo, juliet, sonnet);
    
    // Display the sonnet
    displayMessage("\nA Sonnet Inspired by Their Love:");
    printf("%s\n", sonnet);
    
    // Adding lines to the end of the poem to invite more love
    appendLine(lines[0], "Would that my heart were thine own as well.");
    appendLine(lines[1], "Together, we would break all earthly bonds.");
    
    // Display the modified poem
    displayMessage("\nThe Modified Poem:");
    displayPoem(lines, lineCount);
    
    return 0;
}

void displayPoem(char lines[MAX_LINES][MAX_LINE_LENGTH], int lineCount) {
    for (int i = 0; i < lineCount; i++) {
        printf("%s\n", lines[i]);
    }
}

void mergeLines(char* dest, char* src1, char* src2) {
    snprintf(dest, MAX_LINE_LENGTH * 2, "%s\n%s", src1, src2);
}

void createSonnet(char line1[], char line2[], char *sonnet) {
    snprintf(sonnet, MAX_LINE_LENGTH * 4,
             "My love is like a rose of gentle hue,\n"
             "Oft in dreams, I see thy visage true,\n"
             "%s\n"
             "In darkness, we begin our fateful dance,\n"
             "%s\n"
             "Yet time and fate conspire my heart to chance.", 
             line1, line2);
}

void appendLine(char *poem, const char *line) {
    strcat(poem, "\n");
    strcat(poem, line);
}

void displayMessage(const char *message) {
    printf("%s\n", message);
}