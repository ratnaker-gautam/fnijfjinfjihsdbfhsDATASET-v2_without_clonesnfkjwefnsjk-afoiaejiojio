//Falcon2-11B DATASET v1.0 Category: File Backup System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1000

int main() {
    char source_file[MAX_FILE_SIZE];
    char backup_file[MAX_FILE_SIZE];
    FILE* source_file_ptr;
    FILE* backup_file_ptr;

    // Read source file name from user input
    printf("Enter the name of the file you want to backup: ");
    fgets(source_file, MAX_FILE_SIZE, stdin);

    // Trim trailing newline character from input
    source_file[strcspn(source_file, "\n")] = '\0';

    // Create backup file name by appending "_backup" to source file name
    strcat(backup_file, source_file);
    strcat(backup_file, "_backup.txt");

    // Open source file for reading
    source_file_ptr = fopen(source_file, "r");
    if (source_file_ptr == NULL) {
        printf("Error: Unable to open source file.\n");
        return 1;
    }

    // Open backup file for writing
    backup_file_ptr = fopen(backup_file, "w");
    if (backup_file_ptr == NULL) {
        printf("Error: Unable to open backup file.\n");
        fclose(source_file_ptr);
        return 1;
    }

    // Copy contents of source file to backup file
    fseek(source_file_ptr, 0, SEEK_END);
    int source_file_size = ftell(source_file_ptr);
    fseek(source_file_ptr, 0, SEEK_SET);

    if (fwrite(source_file_ptr, 1, source_file_size, backup_file_ptr)!= source_file_size) {
        printf("Error: Failed to write backup file.\n");
        fclose(backup_file_ptr);
        fclose(source_file_ptr);
        return 1;
    }

    // Close source and backup files
    fclose(source_file_ptr);
    fclose(backup_file_ptr);

    printf("Backup completed successfully.\n");
    return 0;
}