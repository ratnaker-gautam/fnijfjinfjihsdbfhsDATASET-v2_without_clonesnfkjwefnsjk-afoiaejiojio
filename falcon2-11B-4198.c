//Falcon2-11B DATASET v1.0 Category: HTML beautifier ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to beautify HTML code
void beautifyHTML(char* input, int length) {
    char* output = (char*)malloc(length * 2 + 1); // Allocate memory for the output string
    if (output == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(1);
    }
    
    int i = 0; // Variable to keep track of the position in the output string
    while (i < length) {
        if (input[i] == '<') {
            if (input[i + 1] == '/') { // Closing tag
                if (input[i + 2] == '>') { // Closing tag with no content
                    i += 3;
                    continue;
                } else { // Closing tag with content
                    while (input[i + 1]!= '>') {
                        output[i] = input[i + 1];
                        i++;
                    }
                    output[i] = '>';
                    i++;
                }
            } else { // Opening tag
                while (input[i + 1]!= '>') {
                    output[i] = input[i + 1];
                    i++;
                }
                output[i] = '>';
                i++;
            }
        } else {
            output[i] = input[i];
            i++;
        }
    }
    output[i] = '\0'; // Null terminate the output string
    printf("Beautified HTML code: %s\n", output); // Print the beautified HTML code
    free(output); // Free the allocated memory
}

int main() {
    char input[] = "<html><head><title>My Webpage</title></head><body><h1>Welcome to my website!</h1></body></html>";
    int length = strlen(input);
    beautifyHTML(input, length);
    return 0;
}