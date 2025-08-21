//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

// Function to copy a file
int copy_file(const char* source, const char* destination) {
    FILE *src, *dest;
    char buffer[1024];
    size_t bytes;

    // Open the source file for reading
    src = fopen(source, "rb");
    if (src == NULL) {
        perror("Error opening source file");
        return -1;
    }

    // Open the destination file for writing
    dest = fopen(destination, "wb");
    if (dest == NULL) {
        perror("Error creating destination file");
        fclose(src);
        return -1;
    }

    // Copy the file content
    while ((bytes = fread(buffer, 1, sizeof(buffer), src)) > 0) {
        fwrite(buffer, 1, bytes, dest);
    }

    fclose(src);
    fclose(dest);
    return 0;
}

// Function to create the destination directory if it doesn't exist
int create_directory(const char* dir_name) {
    struct stat st = {0};
    if (stat(dir_name, &st) == -1) {
        if (mkdir(dir_name, 0700) == -1) {
            perror("Error creating destination directory");
            return -1;
        }
    }
    return 0;
}

// Main function
int main() {
    char source_file[256];
    char destination_dir[256];
    char destination_file[512];

    printf("Welcome to the File Backup System\n");

    // Get the source file from the user
    printf("Enter the full path of the file to backup: ");
    scanf("%255s", source_file);

    // Get the destination directory from the user
    printf("Enter the destination directory: ");
    scanf("%255s", destination_dir);

    // Create destination directory if it does not exist
    if (create_directory(destination_dir) != 0) {
        return EXIT_FAILURE;
    }

    // Construct full path for the destination file
    snprintf(destination_file, sizeof(destination_file), "%s/%s.bak", destination_dir, basename(source_file));

    // Copy the file
    if (copy_file(source_file, destination_file) == 0) {
        printf("Backup successful! File copied to: %s\n", destination_file);
    } else {
        printf("Backup failed!\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}