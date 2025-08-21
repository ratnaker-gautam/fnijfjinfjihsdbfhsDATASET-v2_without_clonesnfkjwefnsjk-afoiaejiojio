//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1024

// Function Declarations
int countWords(const char *text);
char *fetchPageContent(void);
void pluginMain();

int main() {
    pluginMain();
    return 0;
}

// Function to count words in a given text
int countWords(const char *text) {
    int inWord = 0, count = 0;
    while (*text) {
        if (isspace(*text)) {
            inWord = 0; // We're not in a word anymore
        } else if (!inWord) {
            inWord = 1; // Found the start of a word
            count++;
        }
        text++;
    }
    return count;
}

// Mock function to simulate fetching page content
char *fetchPageContent(void) {
    // Simulating fetching text content from a webpage
    char *content = (char *)malloc(MAX_BUFFER_SIZE);
    if (content == NULL) {
        perror("Failed to allocate memory.");
        exit(EXIT_FAILURE);
    }
    
    // Sample HTML content as a string
    snprintf(content, MAX_BUFFER_SIZE, 
            "<html><head><title>Sample Page</title></head>"
            "<body><p>This is a sample web page.</p>"
            "<p>It contains several words to count.</p></body></html>");
    
    return content;
}

// Main plugin execution function
void pluginMain() {
    char *pageContent = fetchPageContent();
    if (pageContent == NULL) {
        fprintf(stderr, "Failed to fetch page content.\n");
        return;
    }

    const char *start = strstr(pageContent, "<body>");
    const char *end = strstr(pageContent, "</body>");
    if (start && end && start < end) {
        // Extract text between <body> and </body>
        char *bodyContent = (char *)malloc(end - start - 6 + 1); // -6 for "<body>"
        if (bodyContent == NULL) {
            perror("Failed to allocate memory for body content.");
            free(pageContent);
            exit(EXIT_FAILURE);
        }
        
        strncpy(bodyContent, start + 6, end - start - 6);
        bodyContent[end - start - 6] = '\0'; // Null-terminate

        // Count words in the body content
        int wordCount = countWords(bodyContent);
        printf("The page contains %d words.\n", wordCount);
        
        // Clean up
        free(bodyContent);
    } else {
        printf("No content found in the body.\n");
    }
    free(pageContent);
}