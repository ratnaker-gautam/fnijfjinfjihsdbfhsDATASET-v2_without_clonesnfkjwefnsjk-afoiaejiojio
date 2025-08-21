//Code Llama-13B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: shocked
/*
 * A unique C Network Quality of Service (QoS) monitor example program in a shocked style
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LINE_LEN 1024
#define BUF_SIZE 1024

int main() {
    // Declare variables
    char buffer[BUF_SIZE];
    char *line;
    int line_count = 0;
    int word_count = 0;
    int char_count = 0;
    double time_spent;
    clock_t start_time, end_time;

    // Read from stdin
    while (fgets(buffer, sizeof(buffer), stdin)) {
        // Increment line count
        line_count++;

        // Split the line into words
        line = strtok(buffer, " \t\n");
        while (line != NULL) {
            // Increment word count
            word_count++;

            // Increment character count
            char_count += strlen(line);

            // Get the next word
            line = strtok(NULL, " \t\n");
        }
    }

    // Calculate time spent
    end_time = clock();
    time_spent = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    // Print results
    printf("Line Count: %d\n", line_count);
    printf("Word Count: %d\n", word_count);
    printf("Character Count: %d\n", char_count);
    printf("Time Spent: %.2lf seconds\n", time_spent);

    return 0;
}