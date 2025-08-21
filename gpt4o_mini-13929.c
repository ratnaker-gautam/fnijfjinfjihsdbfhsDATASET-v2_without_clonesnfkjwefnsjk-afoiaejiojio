//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINES 100
#define MAX_LENGTH 256

// Structure to hold a line with a character indicating its speaker
typedef struct {
    char speaker[20];
    char text[MAX_LENGTH];
} Line;

// Function to display the play's lines as a dramatic performance
void performPlay(Line lines[], int count) {
    for (int i = 0; i < count; i++) {
        printf("%s: \"%s\"\n", lines[i].speaker, lines[i].text);
    }
}

int main() {
    Line lines[MAX_LINES];
    int lineCount = 0;

    // Lines from the play inspired by Romeo and Juliet
    strcpy(lines[lineCount].speaker, "Romeo");
    strcpy(lines[lineCount].text, "But, soft! What light through yonder window breaks?");
    lineCount++;

    strcpy(lines[lineCount].speaker, "Juliet");
    strcpy(lines[lineCount].text, "O Romeo, Romeo! Wherefore art thou Romeo?");
    lineCount++;

    strcpy(lines[lineCount].speaker, "Romeo");
    strcpy(lines[lineCount].text, "I take thee at thy word:");
    lineCount++;

    strcpy(lines[lineCount].speaker, "Juliet");
    strcpy(lines[lineCount].text, "My bounty is as boundless as the sea,");
    lineCount++;

    strcpy(lines[lineCount].speaker, "Romeo");
    strcpy(lines[lineCount].text, "Thou art so fair and pure.");
    lineCount++;

    strcpy(lines[lineCount].speaker, "Juliet");
    strcpy(lines[lineCount].text, "What if it be a poison which the friar?");
    lineCount++;

    strcpy(lines[lineCount].speaker, "Romeo");
    strcpy(lines[lineCount].text, "Let me be willing to end this mourning night,");
    lineCount++;

    strcpy(lines[lineCount].speaker, "Juliet");
    strcpy(lines[lineCount].text, "If that thy love be honorable,");
    lineCount++;

    strcpy(lines[lineCount].speaker, "Romeo");
    strcpy(lines[lineCount].text, "I would no longer be thy sweet lover.");
    lineCount++;

    strcpy(lines[lineCount].speaker, "Juliet");
    strcpy(lines[lineCount].text, "What dreams may come when we have shuffled off this mortal coil?");
    lineCount++;

    strcpy(lines[lineCount].speaker, "Romeo");
    strcpy(lines[lineCount].text, "I would willingly face the wrath of fate for thee.");
    lineCount++;

    strcpy(lines[lineCount].speaker, "Juliet");
    strcpy(lines[lineCount].text, "Alas, this sadness doth plague my heart.");
    lineCount++;

    strcpy(lines[lineCount].speaker, "Romeo");
    strcpy(lines[lineCount].text, "Our love is like the ocean, endless and deep.");
    lineCount++;

    strcpy(lines[lineCount].speaker, "Juliet");
    strcpy(lines[lineCount].text, "As long as the stars do shines above, so will my love.");
    lineCount++;

    strcpy(lines[lineCount].speaker, "Romeo");
    strcpy(lines[lineCount].text, "Therefore with let us vow, to never be apart.");
    lineCount++;

    strcpy(lines[lineCount].speaker, "Juliet");
    strcpy(lines[lineCount].text, "For I am here and I am thine forevermore.");
    lineCount++;

    // Add more lines to the play as needed
    // Only added a few for brevity, feel free to expand!

    printf("Dramatic Performance of Romeo and Juliet:\n");
    performPlay(lines, lineCount);

    return 0;
}