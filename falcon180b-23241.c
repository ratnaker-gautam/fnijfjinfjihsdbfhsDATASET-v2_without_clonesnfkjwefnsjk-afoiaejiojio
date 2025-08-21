//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_FILE_CONTENTS_LENGTH 1000000
#define BACKUP_FILE_EXTENSION ".bak"

typedef struct {
    char filename[MAX_FILE_NAME_LENGTH];
    char contents[MAX_FILE_CONTENTS_LENGTH];
} File;

int main() {
    int num_files;
    File files[100];
    char filename[MAX_FILE_NAME_LENGTH];

    // Get number of files to backup
    printf("Enter number of files to backup: ");
    scanf("%d", &num_files);

    // Prompt user for file names and contents
    for (int i = 0; i < num_files; i++) {
        printf("Enter filename for file %d: ", i + 1);
        scanf("%s", filename);
        strcpy(files[i].filename, filename);

        printf("Enter contents for file %s: ", filename);
        fgets(files[i].contents, MAX_FILE_CONTENTS_LENGTH, stdin);
        files[i].contents[strcspn(files[i].contents, "\n")] = '\0';
    }

    // Backup files
    for (int i = 0; i < num_files; i++) {
        char backup_filename[MAX_FILE_NAME_LENGTH];
        strcpy(backup_filename, files[i].filename);
        strcat(backup_filename, BACKUP_FILE_EXTENSION);

        FILE *backup_file = fopen(backup_filename, "w");
        if (backup_file == NULL) {
            printf("Error creating backup file %s\n", backup_filename);
            exit(1);
        }

        fwrite(files[i].contents, strlen(files[i].contents), 1, backup_file);
        fclose(backup_file);
    }

    printf("Backup complete!\n");
    return 0;
}