//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

// Function to get current timestamp as a string
void get_current_timestamp(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, size, "%Y%m%d_%H%M%S", tm_info);
}

// Function to perform file backup
int backup_file(const char *src_file) {
    FILE *source, *destination;
    char dest_file[256];
    char timestamp[20];

    // Get the current timestamp
    get_current_timestamp(timestamp, sizeof(timestamp));

    // Prepare destination file name
    snprintf(dest_file, sizeof(dest_file), "%s_backup_%s.txt", src_file, timestamp);

    // Open source file for reading
    source = fopen(src_file, "rb");
    if (source == NULL) {
        perror("Failed to open source file");
        return -1;
    }

    // Open destination file for writing
    destination = fopen(dest_file, "wb");
    if (destination == NULL) {
        perror("Failed to create backup file");
        fclose(source);
        return -1;
    }

    // Buffer for reading/writing data
    char buffer[1024];
    size_t bytes;

    // Read from the source file and write to the destination file
    while ((bytes = fread(buffer, 1, sizeof(buffer), source)) > 0) {
        fwrite(buffer, 1, bytes, destination);
    }

    // Check for errors during file I/O
    if (ferror(source)) {
        perror("Error reading the source file");
    }
    if (ferror(destination)) {
        perror("Error writing to the backup file");
    }

    // Close files
    fclose(source);
    fclose(destination);

    printf("Backup of '%s' created as '%s'\n", src_file, dest_file);
    return 0;
}

// Function to display usage
void display_usage() {
    printf("Usage: file_backup <source_file>\n");
}

int main(int argc, char *argv[]) {
    // Check for correct number of arguments
    if (argc != 2) {
        display_usage();
        return EXIT_FAILURE;
    }

    // Start the backup process
    int result = backup_file(argv[1]);
    return result == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}