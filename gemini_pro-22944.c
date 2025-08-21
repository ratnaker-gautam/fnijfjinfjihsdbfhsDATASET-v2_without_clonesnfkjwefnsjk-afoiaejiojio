//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Create a file backup system
    char *src = "source.txt";
    char *dest = "backup.txt";

    // Open the source file
    FILE *src_file = fopen(src, "r");
    if (src_file == NULL) {
        perror("Error opening source file");
        return EXIT_FAILURE;
    }

    // Create the destination file
    FILE *dest_file = fopen(dest, "w");
    if (dest_file == NULL) {
        perror("Error creating destination file");
        fclose(src_file);
        return EXIT_FAILURE;
    }

    // Copy the source file to the destination file
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), src_file) != NULL) {
        fputs(buffer, dest_file);
    }

    // Close the files
    fclose(src_file);
    fclose(dest_file);

    // Create a backup log
    char *log = "backup.log";
    FILE *log_file = fopen(log, "a");
    if (log_file == NULL) {
        perror("Error opening log file");
        return EXIT_FAILURE;
    }

    // Get the current time
    time_t now = time(NULL);
    struct tm *tm_now = localtime(&now);

    // Write the backup log entry
    fprintf(log_file, "Backup created on %s\n", asctime(tm_now));

    // Close the log file
    fclose(log_file);

    return EXIT_SUCCESS;
}