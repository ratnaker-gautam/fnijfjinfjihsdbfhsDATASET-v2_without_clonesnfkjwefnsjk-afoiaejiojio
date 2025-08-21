//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Define constants */
#define MAX_URL_LEN 256
#define MAX_TITLE_LEN 1024

/* Function prototypes */
void display_title(const char *url, const char *title);
void extract_title(const char *html, char *title);

/* Main function */
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <html_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *html_file = argv[1];
    FILE *file = fopen(html_file, "r");
    
    if (!file) {
        perror("Failed to open file");
        return EXIT_FAILURE;
    }

    char *url = html_file; // In a real plugin, this would be the current page URL
    char html[MAX_TITLE_LEN * 2]; // Buffer to hold the HTML content
    char title[MAX_TITLE_LEN] = {0}; // Buffer to hold the extracted title
    
    fread(html, sizeof(char), sizeof(html) - 1, file);
    fclose(file);
    
    extract_title(html, title);
    display_title(url, title);

    return EXIT_SUCCESS;
}

/* Function to extract the title from HTML content */
void extract_title(const char *html, char *title) {
    const char *start = strstr(html, "<title>");
    const char *end = strstr(html, "</title>");

    if (start && end) {
        start += strlen("<title>");
        size_t title_length = end - start;
        if (title_length < MAX_TITLE_LEN) {
            strncpy(title, start, title_length);
            title[title_length] = '\0'; // Null-terminate the string
        } else {
            strncpy(title, start, MAX_TITLE_LEN - 1);
            title[MAX_TITLE_LEN - 1] = '\0'; // Ensure null-termination
        }
    } else {
        strncpy(title, "No Title Found", MAX_TITLE_LEN - 1);
        title[MAX_TITLE_LEN - 1] = '\0'; // Null-terminate the string
    }
}

/* Function to display the title in a simple manner */
void display_title(const char *url, const char *title) {
    printf("URL: %s\n", url);
    printf("Page Title: %s\n", title);
}