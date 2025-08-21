//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdint.h>

#define BUFFER_SIZE 1024

// Function to count words in a string
int count_words(const char *str) {
    int count = 0;
    int in_word = 0;
    
    while (*str) {
        if (*str == ' ' || *str == '\n' || *str == '\t') {
            if (in_word) {
                in_word = 0;
            }
        } else {
            if (!in_word) {
                in_word = 1;
                count++;
            }
        }
        str++;
    }
    
    return count;
}

// Function to read input from stdin
void read_input() {
    char buffer[BUFFER_SIZE];

    // Read JSON based input until EOF and process the commands
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        // Assuming we are receiving JSON formatted string
        // {"text": "your input text here"}

        char *text_start = strstr(buffer, "\"text\": \"");
        if (text_start) {
            text_start += strlen("\"text\": \"");
            char *text_end = strstr(text_start, "\"");
            if (text_end) {
                *text_end = '\0'; // null terminate to isolate the string
                int word_count = count_words(text_start);
                // Prepare the JSON output
                printf("{\"wordCount\": %d}\n", word_count);
                fflush(stdout); // Flush output to make sure it sends the response
            } else {
                fprintf(stderr, "Error: Malformed input.\n");
            }
        } else {
            fprintf(stderr, "Error: 'text' key not found in input.\n");
        }
    }
}

int main() {
    // Execute the read_input function to process messages
    read_input();

    return 0;
}