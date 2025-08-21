//Falcon2-11B DATASET v1.0 Category: Text to ASCII art generator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

// Function to convert a given C source code into ASCII art
void convertToASCII(char *sourceCode, int width) {
    int i, j, k;
    char c;
    char *line = NULL;
    int lineLength = 0;

    for (i = 0; sourceCode[i]!= '\0'; i++) {
        c = sourceCode[i];
        if (c == '\n') {
            lineLength = strlen(line);
            if (lineLength > width) {
                printf(" ");
                for (j = 0; j < (width - lineLength); j++) {
                    printf(" ");
                }
                printf("%s\n", line);
                lineLength = strlen(line);
                line = NULL;
            } else {
                printf("%s", line);
                lineLength = strlen(line);
                line = NULL;
            }
        } else {
            if (line == NULL) {
                line = malloc(sizeof(char) * (width + 2));
                sprintf(line, "%c", c);
            } else {
                sprintf(&line[lineLength], "%c", c);
                lineLength++;
            }
        }
    }
    if (line!= NULL) {
        printf("%s", line);
        free(line);
        line = NULL;
    }
}

// Main function
int main() {
    char sourceCode[] = "Hello, World!";
    int width = 40;
    convertToASCII(sourceCode, width);
    return 0;
}