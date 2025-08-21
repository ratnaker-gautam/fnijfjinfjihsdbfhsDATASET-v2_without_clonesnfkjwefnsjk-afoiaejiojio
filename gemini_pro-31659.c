//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: enthusiastic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

int main() {
    // Let's embark on an exciting log analysis expedition!

    // Declare variables like a seasoned explorer.
    FILE *logfile;
    char line[1024];
    int line_number = 1;
    char *token;
    int num_errors = 0;
    int num_warnings = 0;
    int num_infos = 0;

    // Open the logfile like a treasure chest.
    logfile = fopen("log.txt", "r");
    if (logfile == NULL) {
        printf("Oh no! The logfile is missing. Abort mission!\n");
        return 1;
    }

    // Read each line like a codebreaker.
    while (fgets(line, sizeof(line), logfile)) {
        // Parse the line like a master detective.
        token = strtok(line, " ");
        while (token != NULL) {
            // Check for errors like a hawk.
            if (strstr(token, "ERROR")) {
                num_errors++;
                printf("Error detected on line %d: %s\n", line_number, token);
            }
            // Spot warnings like a vigilant sentinel.
            else if (strstr(token, "WARNING")) {
                num_warnings++;
                printf("Warning issued on line %d: %s\n", line_number, token);
            }
            // Count infos like a meticulous scholar.
            else if (strstr(token, "INFO")) {
                num_infos++;
            }
            token = strtok(NULL, " ");
        }
        line_number++;
    }

    // Close the logfile with a satisfied grin.
    fclose(logfile);

    // Present findings like a seasoned captain.
    printf("\nLog analysis report:\n");
    printf("-------------------------\n");
    printf("Number of errors: %d\n", num_errors);
    printf("Number of warnings: %d\n", num_warnings);
    printf("Number of infos: %d\n", num_infos);

    // Celebrate the successful mission with a triumphant cheer.
    printf("\nMission accomplished! Log analysis complete.\n");

    return 0;
}