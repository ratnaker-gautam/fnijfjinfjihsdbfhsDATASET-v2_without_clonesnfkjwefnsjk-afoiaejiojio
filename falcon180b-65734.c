//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LINE_LENGTH 1000

// Function to remove leading/trailing white spaces from a string
void trim(char *str) {
    int i, j;
    for (i = 0; i < strlen(str); i++) {
        if (!isspace(str[i])) {
            break;
        }
    }
    for (j = strlen(str) - 1; j >= i; j--) {
        if (!isspace(str[j])) {
            break;
        }
        str[j] = '\0';
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char filename[MAX_LINE_LENGTH];
    char backup_filename[MAX_LINE_LENGTH];
    time_t current_time;
    struct tm *time_info;
    int i;

    // Get the filename from the user
    printf("Enter the filename to backup: ");
    fgets(filename, MAX_LINE_LENGTH, stdin);
    trim(filename);

    // Check if the file exists
    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: File not found.\n");
        return 1;
    }

    // Close the file
    fclose(file);

    // Create the backup filename
    current_time = time(NULL);
    time_info = localtime(&current_time);
    strftime(backup_filename, MAX_LINE_LENGTH, "%Y%m%d_%H%M%S", time_info);
    strcat(backup_filename, ".bak");

    // Backup the file
    if (rename(filename, backup_filename)!= 0) {
        printf("Error: Failed to backup file.\n");
        return 1;
    }

    // Print the backup filename
    printf("File backed up to %s.\n", backup_filename);

    return 0;
}