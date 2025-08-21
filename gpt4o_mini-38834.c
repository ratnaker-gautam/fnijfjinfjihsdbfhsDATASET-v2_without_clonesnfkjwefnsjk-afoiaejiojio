//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

// Function to check if the source file exists
int file_exists(const char *filename) {
    struct stat buffer;
    return (stat(filename, &buffer) == 0);
}

// Function to create a backup of the file
void create_backup(const char *source, const char *dest) {
    FILE *src_file, *dest_file;
    char ch;

    src_file = fopen(source, "rb");
    if (src_file == NULL) {
        perror("Error opening source file");
        exit(EXIT_FAILURE);
    }

    dest_file = fopen(dest, "wb");
    if (dest_file == NULL) {
        fclose(src_file);
        perror("Error opening destination file");
        exit(EXIT_FAILURE);
    }

    // Copying contents
    while ((ch = fgetc(src_file)) != EOF) {
        fputc(ch, dest_file);
    }

    printf("Backup created successfully: %s -> %s\n", source, dest);

    fclose(src_file);
    fclose(dest_file);
}

// Function to generate the backup file name
void generate_backup_name(char *backup_name, const char *source) {
    strcpy(backup_name, source);
    strcat(backup_name, ".bak");
}

// Function to prompt user for filename and backup location
void prompt_user(char *source, char *destination) {
    printf("Enter the name of the file to backup: ");
    fgets(source, 256, stdin);
    source[strcspn(source, "\n")] = 0; // Remove newline character

    printf("Enter the destination for backup: ");
    fgets(destination, 256, stdin);
    destination[strcspn(destination, "\n")] = 0; // Remove newline character
}

int main() {
    char source[256], destination[256], backup_name[260];

    // Take input from user
    prompt_user(source, destination);

    // Check if the source file exists
    if (!file_exists(source)) {
        fprintf(stderr, "Source file does not exist: %s\n", source);
        exit(EXIT_FAILURE);
    }

    // Check if destination is provided
    if (strlen(destination) == 0) {
        generate_backup_name(backup_name, source);
    } else {
        snprintf(backup_name, sizeof(backup_name), "%s/%s.bak", destination, source);
    }

    // Create the backup
    create_backup(source, backup_name);

    return 0;
}