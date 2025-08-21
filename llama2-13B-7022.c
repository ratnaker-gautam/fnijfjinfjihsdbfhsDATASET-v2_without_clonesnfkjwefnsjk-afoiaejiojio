//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1024
#define MAX_LOVE_MESSAGES 10

typedef struct {
    char *message;
    int frequency;
} love_message_t;

int main(void) {
    char *log_file = "love_log.txt";
    char *current_line;
    int line_number = 0;
    love_message_t love_messages[MAX_LOVE_MESSAGES];
    int i = 0;

    // Open the log file
    FILE *log_file_ptr = fopen(log_file, "r");
    if (log_file_ptr == NULL) {
        perror("Error opening log file");
        return 1;
    }

    // Read the log file line by line
    while ((current_line = fgets(NULL, 0, log_file_ptr)) != NULL) {
        // Count the number of lines
        line_number++;

        // Check if the line is a love message
        if (strstr(current_line, "I love you") != NULL) {
            // Extract the message and its frequency
            char *message = strtok(current_line, " ");
            int frequency = atoi(strtok(NULL, " "));

            // Add the message to the array
            love_messages[i].message = message;
            love_messages[i].frequency = frequency;

            // Increment the index
            i++;

            // Check if we reached the maximum number of messages
            if (i >= MAX_LOVE_MESSAGES) {
                break;
            }
        }
    }

    // Print the love messages
    for (int j = 0; j < i; j++) {
        printf("Message %d: %s (%d times)\n", j, love_messages[j].message, love_messages[j].frequency);
    }

    // Close the log file
    fclose(log_file_ptr);

    return 0;
}