//Code Llama-13B DATASET v1.0 Category: HTML beautifier ; Style: shape shifting
// HTML beautifier program in shape shifting style

#include <stdio.h>
#include <string.h>

// Function to convert a string to uppercase
void toUpperCase(char* str) {
    int i = 0;
    while (str[i] != '\0') {
        if (str[i] >= 'a' && str[i] <= 'z') {
            str[i] = str[i] - 32;
        }
        i++;
    }
}

// Function to convert a string to lowercase
void toLowerCase(char* str) {
    int i = 0;
    while (str[i] != '\0') {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            str[i] = str[i] + 32;
        }
        i++;
    }
}

// Function to beautify HTML code
void beautifyHTML(char* html) {
    char* start = html;
    char* end = html;
    while (*end != '\0') {
        if (*end == '<') {
            // Check if the tag is a closing tag
            if (*(end + 1) == '/') {
                // If the tag is a closing tag, convert it to uppercase
                toUpperCase(end + 1);
            } else {
                // If the tag is an opening tag, convert it to lowercase
                toLowerCase(end);
            }
        }
        end++;
    }
}

int main() {
    // Example HTML code
    char html[] = "<HTML><HEAD><TITLE>HTML beautifier</TITLE></HEAD><BODY><H1>Beautify HTML</H1><P>This is an example of HTML beautifier</P></BODY></HTML>";
    beautifyHTML(html);
    printf("%s\n", html);
    return 0;
}