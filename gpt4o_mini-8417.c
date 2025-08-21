//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LOG_FILE "application.log"
#define MAX_LINE_LENGTH 256

void analyzeLogLine(const char* line) {
    // For simplicity, let's say we are interested in ERROR and WARNING messages
    if (strstr(line, "ERROR") != NULL) {
        printf("🚨 ERROR Detected: %s\n", line);
    } else if (strstr(line, "WARNING") != NULL) {
        printf("⚠️ WARNING Detected: %s\n", line);
    } else {
        printf("ℹ️ INFO: %s\n", line);
    }
}

void printUsage() {
    printf("Usage: log_analyzer <log_file>\n");
    printf("Analyzes the log file for ERROR and WARNING messages.\n");
}

int main(int argc, char *argv[]) {
    // Introducing some spice with these variables
    FILE *file;
    char line[MAX_LINE_LENGTH];

    // Check if the user provided a log file
    if (argc != 2) {
        printUsage();
        return EXIT_FAILURE;
    }

    // Open the file
    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening log file");
        return EXIT_FAILURE;
    }

    printf("📖 Analyzing log file: %s\n", argv[1]);
    
    // Read the log file line by line
    while (fgets(line, sizeof(line), file)) {
        // Remove new line character, if present
        line[strcspn(line, "\n")] = 0;
        analyzeLogLine(line);
    }

    // Don't forget to close that file, folks!
    fclose(file);
    printf("✅ Log analysis complete. Happy coding!\n");

    return EXIT_SUCCESS;
}