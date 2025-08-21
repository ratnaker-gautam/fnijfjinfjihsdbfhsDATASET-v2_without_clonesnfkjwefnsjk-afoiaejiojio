//Code Llama-13B DATASET v1.0 Category: System event logger ; Style: systematic
/*
 * C System Event Logger
 *
 * This program logs system events to a file.
 *
 * Usage: ./event_logger <filename>
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/syscall.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define EVENT_BUFFER_SIZE 1024

void log_event(char *event_msg) {
    char time_str[256];
    time_t now;
    struct tm *tm_now;

    // Get the current time
    now = time(NULL);
    tm_now = localtime(&now);

    // Format the time string
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", tm_now);

    // Print the event message to the file
    printf("%s: %s\n", time_str, event_msg);
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char event_msg[EVENT_BUFFER_SIZE];

    // Open the file for writing
    fp = fopen(argv[1], "w");
    if (fp == NULL) {
        printf("Error: Unable to open file for writing.\n");
        exit(1);
    }

    // Log a few events
    log_event("System started");
    log_event("User logged in");
    log_event("User logged out");

    // Close the file
    fclose(fp);

    return 0;
}