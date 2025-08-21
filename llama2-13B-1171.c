//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1024
#define MIN_LENGTH 10

// Structure to hold a single log message
typedef struct {
    char *message;
    int length;
} log_message_t;

// Array to store all log messages
log_message_t logs[100];
int num_logs = 0;

// Function to read log messages from standard input
void read_logs() {
    char line[MAX_LENGTH];
    while (fgets(line, MAX_LENGTH, stdin) != NULL) {
        // Ignore empty lines and comments
        if (strlen(line) <= MIN_LENGTH || line[0] == '#') continue;

        // Tokenize the line into message and length
        char *message = strtok(line, " ");
        int length = strcspn(message, " ");

        // Add the message to the array
        logs[num_logs].message = message;
        logs[num_logs].length = length;
        num_logs++;
    }
}

// Function to print the log messages
void print_logs() {
    for (int i = 0; i < num_logs; i++) {
        printf("%s%*s", logs[i].message, logs[i].length, "");
    }
}

int main() {
    // Read the logs from standard input
    read_logs();

    // Print the logs
    print_logs();

    return 0;
}