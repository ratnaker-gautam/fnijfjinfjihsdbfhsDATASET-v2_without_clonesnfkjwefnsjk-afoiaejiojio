//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    // Define the maximum number of files to be backed up
    int max_files = 10;

    // Create an array of file names
    char *file_names[] = {"file1.txt", "file2.txt", "file3.txt", "file4.txt", "file5.txt"};

    // Define the backup directory
    char *backup_dir = "backup/";

    // Create a timestamp for the backup
    time_t timestamp = time(NULL);
    char *time_str = ctime(&timestamp);

    // Create a new directory for the backup
    mkdir(backup_dir, 0700);

    // Loop through the file names and copy each file to the backup directory
    for (int i = 0; i < max_files; i++) {
        // Open the source file
        FILE *source_file = fopen(file_names[i], "r");

        // Check if the file was opened successfully
        if (source_file == NULL) {
            printf("Error opening file %s\n", file_names[i]);
            continue;
        }

        // Open the destination file
        char *destination_file_name = malloc(strlen(backup_dir) + strlen(file_names[i]) + 1);
        sprintf(destination_file_name, "%s%s", backup_dir, file_names[i]);
        FILE *destination_file = fopen(destination_file_name, "w");

        // Check if the file was opened successfully
        if (destination_file == NULL) {
            printf("Error opening file %s\n", destination_file_name);
            fclose(source_file);
            continue;
        }

        // Copy the contents of the source file to the destination file
        char buffer[1024];
        while (fgets(buffer, sizeof(buffer), source_file) != NULL) {
            fputs(buffer, destination_file);
        }

        // Close the source and destination files
        fclose(source_file);
        fclose(destination_file);
    }

    // Print a success message
    printf("Backup completed at %s", time_str);

    return 0;
}