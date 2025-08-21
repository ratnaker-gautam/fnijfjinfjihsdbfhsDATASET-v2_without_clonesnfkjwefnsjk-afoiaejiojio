//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LEN 256
#define MAX_BACKUP_FILES 10

typedef struct {
    char file_name[MAX_FILE_NAME_LEN];
    time_t timestamp;
} BackupFile;

int main() {
    char input_file_name[MAX_FILE_NAME_LEN];
    char backup_folder_path[MAX_FILE_NAME_LEN];
    char backup_file_name[MAX_FILE_NAME_LEN];
    FILE *input_file, *backup_file;
    BackupFile backup_files[MAX_BACKUP_FILES];
    int num_backup_files = 0;
    time_t current_timestamp;
    char choice;

    printf("Welcome to the File Backup System!\n");

    // Get the input file name
    printf("Enter the name of the file you want to backup: ");
    scanf("%s", input_file_name);

    // Get the backup folder path
    printf("Enter the path of the backup folder: ");
    scanf("%s", backup_folder_path);

    // Append the input file name to the backup file name
    strcpy(backup_file_name, backup_folder_path);
    strcat(backup_file_name, "/");
    strcat(backup_file_name, input_file_name);

    // Open the input file
    input_file = fopen(input_file_name, "rb");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    // Get the current timestamp
    time(&current_timestamp);

    // Create the backup file
    backup_file = fopen(backup_file_name, "wb");
    if (backup_file == NULL) {
        printf("Error: Could not create backup file.\n");
        return 1;
    }

    // Backup the input file
    while ((choice = fgetc(input_file))!= EOF) {
        fputc(choice, backup_file);
    }

    // Close the files
    fclose(input_file);
    fclose(backup_file);

    // Add the backup file to the backup files list
    strcpy(backup_files[num_backup_files].file_name, input_file_name);
    backup_files[num_backup_files].timestamp = current_timestamp;
    num_backup_files++;

    // Print the backup files list
    printf("\nBackup files:\n");
    for (int i = 0; i < num_backup_files; i++) {
        printf("%s - %s\n", ctime(&backup_files[i].timestamp), backup_files[i].file_name);
    }

    return 0;
}