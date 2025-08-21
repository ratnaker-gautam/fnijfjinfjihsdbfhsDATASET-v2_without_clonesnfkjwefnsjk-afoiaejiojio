//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

// Define the plugin name and version
#define PLUGIN_NAME "SimpleHighlighter"
#define PLUGIN_VERSION "1.0"

// Function to highlight keywords in HTML
void highlight_keywords(const char *html, const char *keyword) {
    const char *highlight_start = "<span style=\"background-color:yellow;\">";
    const char *highlight_end = "</span>";
    
    // Allocate sufficient memory for the new HTML string
    size_t new_length = strlen(html) + strlen(highlight_start) + strlen(highlight_end) + 1;
    char *new_html = (char *)malloc(new_length);
    
    if (!new_html) {
        perror("Failed to allocate memory");
        return;
    }
    
    // Replace occurrences of the keyword with highlighted HTML
    char *start_pos = strstr(html, keyword);
    if (start_pos) {
        size_t prefix_length = start_pos - html;
        snprintf(new_html, new_length, "%.*s%s%s%s", 
                (int)prefix_length, html, 
                highlight_start, keyword, highlight_end);
    } else {
        // If keyword is not found, keep original HTML
        strncpy(new_html, html, new_length);
    }
    
    printf("%s\n", new_html);
    
    // Clean up
    free(new_html);
}

// Struct to hold thread arguments
typedef struct {
    char *html;
    char *keyword;
} thread_args_t;

// Thread function to process HTML highlighting
void *thread_highlighter(void *args) {
    thread_args_t *thread_args = (thread_args_t *)args;
    
    highlight_keywords(thread_args->html, thread_args->keyword);
    
    free(thread_args->html);
    free(thread_args->keyword);
    free(thread_args);
    
    return NULL;
}

// Main plugin function to initiate highlighting
void init_highlighter(const char *html, const char *keyword) {
    pthread_t thread_id;
    thread_args_t *args = (thread_args_t *)malloc(sizeof(thread_args_t));
    
    if (!args) {
        perror("Failed to allocate memory for thread arguments");
        return;
    }
    
    // Duplicate strings for thread safety
    args->html = strdup(html);
    args->keyword = strdup(keyword);
    
    if (pthread_create(&thread_id, NULL, thread_highlighter, (void *)args) != 0) {
        perror("Failed to create thread");
        free(args->html);
        free(args->keyword);
        free(args);
        return;
    }
    
    // Wait for the thread to complete
    pthread_join(thread_id, NULL);
}

// Main function for demonstration purposes
int main() {
    const char *html = "<html><body>This is a sample text where the keyword is highlighted.</body></html>";
    const char *keyword = "keyword";
    
    printf("Plugin: %s Version: %s\n", PLUGIN_NAME, PLUGIN_VERSION);
    init_highlighter(html, keyword);
    
    return 0;
}