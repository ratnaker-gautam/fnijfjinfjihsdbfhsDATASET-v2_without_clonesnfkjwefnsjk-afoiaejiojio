//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the IDS signature database
static const char **SIG_DB[] = {
    "[\\[]root[\\]]:.*$",
    "su root.*$",
    "passwd.*root.*$"
};

// Define the IDS alert message
static const char *ALERT_MSG = "INTRUSION DETECTED: %s";

// Main function
int main(int argc, char **argv) {
    // Check for command-line arguments
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <log file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the log file
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Read each line from the log file
    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Check each signature against the line
        for (int i = 0; i < sizeof(SIG_DB) / sizeof(SIG_DB[0]); i++) {
            if (strstr(line, SIG_DB[i]) != NULL) {
                // Print the alert message
                printf(ALERT_MSG, SIG_DB[i]);

                // Close the log file and exit
                fclose(fp);
                return EXIT_SUCCESS;
            }
        }
    }

    // Close the log file
    fclose(fp);

    // No intrusions detected
    printf("No intrusions detected.\n");

    return EXIT_SUCCESS;
}