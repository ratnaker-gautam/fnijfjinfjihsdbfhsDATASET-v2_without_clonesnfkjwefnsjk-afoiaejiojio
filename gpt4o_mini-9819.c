//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <time.h>
#include <string.h>

// Function to get file metadata
void get_file_metadata(const char *filename) {
    struct stat file_info;

    // Check if the file exists and retrieves information
    if (stat(filename, &file_info) != 0) {
        perror("Error retrieving file metadata");
        return;
    }

    // Determine file type
    printf("Metadata for file: %s\n", filename);
    printf("-------------------------------------------------\n");
    
    // File size
    printf("File Size: %lld bytes\n", (long long)file_info.st_size);
    
    // Last modified time
    char time_buffer[80];
    struct tm *tm_info;
    tm_info = localtime(&file_info.st_mtime);

    strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", tm_info);
    printf("Last Modified: %s\n", time_buffer);

    // File permissions
    printf("File Permissions: \n");
    printf((file_info.st_mode & S_IRUSR) ? "Read " : "No Read ");
    printf((file_info.st_mode & S_IWUSR) ? "Write " : "No Write ");
    printf((file_info.st_mode & S_IXUSR) ? "Execute " : "No Execute ");
    printf("\n");

    // Number of hard links
    printf("Number of Hard Links: %ld\n", file_info.st_nlink);

    // File type
    if (S_ISREG(file_info.st_mode)) {
        printf("File Type: Regular File\n");
    } else if (S_ISDIR(file_info.st_mode)) {
        printf("File Type: Directory\n");
    } else if (S_ISLNK(file_info.st_mode)) {
        printf("File Type: Symbolic Link\n");
    } else if (S_ISCHR(file_info.st_mode)) {
        printf("File Type: Character Device\n");
    } else if (S_ISBLK(file_info.st_mode)) {
        printf("File Type: Block Device\n");
    } else if (S_ISFIFO(file_info.st_mode)) {
        printf("File Type: FIFO\n");
    } else if (S_ISSOCK(file_info.st_mode)) {
        printf("File Type: Socket\n");
    } else {
        printf("File Type: Unknown\n");
    }

    printf("-------------------------------------------------\n\n");
}

// Function to prompt the user for a filename
void prompt_for_filename() {
    char filename[256];

    printf("Enter the filename to extract metadata (or 'exit' to quit): ");
    while (fgets(filename, sizeof(filename), stdin)) {
        // Remove newline character from filename
        filename[strcspn(filename, "\n")] = 0;

        if (strcmp(filename, "exit") == 0) {
            break;
        }

        get_file_metadata(filename);
        printf("Enter another filename (or 'exit' to quit): ");
    }
}

int main() {
    printf("Welcome to the C Metadata Extractor!\n");
    printf("This program retrieves metadata for files in the current directory.\n\n");

    prompt_for_filename();

    printf("Thank you for using the Metadata Extractor. Goodbye!\n");
    return 0;
}