//Falcon2-11B DATASET v1.0 Category: HTML beautifier ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to beautify HTML code
void beautifyHTML(char* htmlCode) {
    // Convert HTML code to a string
    char* htmlString = strdup(htmlCode);
    
    // Count the number of opening and closing tags
    int openTagsCount = 0;
    int closingTagsCount = 0;
    int i;
    for (i = 0; htmlString[i]!= '\0'; i++) {
        if (htmlString[i] == '<') {
            if (htmlString[i + 1] == '/') {
                closingTagsCount++;
            } else {
                openTagsCount++;
            }
        }
    }
    
    // Adjust opening and closing tags
    char* tagString = (char*)malloc(strlen(htmlString) * sizeof(char));
    strcpy(tagString, htmlString);
    char* openTag = strtok(tagString, "<");
    char* closingTag = strtok(NULL, ">");
    int adjust = 0;
    while (openTag!= NULL && closingTag!= NULL) {
        if (openTag[strlen(openTag) - 1]!= '/') {
            adjust += openTagsCount - closingTagsCount;
        }
        strcat(tagString, openTag);
        strcat(tagString, closingTag);
        openTag = strtok(NULL, "<");
        closingTag = strtok(NULL, ">");
    }
    
    // Beautify HTML code
    int newLineCount = 0;
    char* token = strtok(tagString, " \t");
    while (token!= NULL) {
        if (token[0] == '<') {
            char* closingTag = strchr(token, '>');
            if (closingTag!= NULL) {
                *closingTag = '\0';
                strcat(tagString, " \n");
                newLineCount++;
            }
        } else if (token[0] == '/' && token[1] == '/') {
            char* closingTag = strchr(token, '>');
            if (closingTag!= NULL) {
                *closingTag = '\0';
                strcat(tagString, " \n");
                newLineCount++;
            }
        } else if (token[0] == '/' && token[1] == '>') {
            char* openingTag = strchr(token, '<');
            if (openingTag!= NULL) {
                *openingTag = '\0';
                strcat(tagString, " \n");
                newLineCount++;
            }
        }
        token = strtok(NULL, " \t");
    }
    
    // Add new lines to adjust tags
    if (newLineCount > 0) {
        int adjust = newLineCount * adjust;
        strcat(tagString, "\n");
        for (i = 0; i < adjust; i++) {
            strcat(tagString, "\n");
        }
    }
    
    // Print beautified HTML code
    printf("%s\n", tagString);
    
    // Free memory
    free(tagString);
    free(htmlString);
}

int main() {
    // Test HTML code
    char htmlCode[] = "<html><head><title>Example</title></head><body><p>This is an example of HTML code.</p></body></html>";
    beautifyHTML(htmlCode);
    return 0;
}