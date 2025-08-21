//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_FILE_SIZE 1000000 // 1 MB

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    char backup_file_name[MAX_FILE_NAME_LENGTH];
    int file_size;
    char file_data[MAX_FILE_SIZE];
} File;

int main() {
    int num_files, i;
    File files[10];

    printf("Enter the number of files to backup: ");
    scanf("%d", &num_files);

    for (i = 0; i < num_files; i++) {
        printf("\nEnter file name for file %d: ", i+1);
        scanf("%s", files[i].file_name);

        printf("Enter backup file name for file %d: ", i+1);
        scanf("%s", files[i].backup_file_name);

        printf("Enter file size for file %d: ", i+1);
        scanf("%d", &files[i].file_size);

        if (files[i].file_size > MAX_FILE_SIZE) {
            printf("Error: File size exceeds maximum limit of 1 MB.\n");
            return 1;
        }

        printf("Enter file data for file %d:\n", i+1);
        fgets(files[i].file_data, MAX_FILE_SIZE, stdin);
        files[i].file_data[strcspn(files[i].file_data, "\n")] = '\0';
    }

    for (i = 0; i < num_files; i++) {
        FILE *file_ptr = fopen(files[i].file_name, "wb");
        if (file_ptr == NULL) {
            printf("Error: Could not open file %s for writing.\n", files[i].file_name);
            return 1;
        }

        fwrite(files[i].file_data, 1, files[i].file_size, file_ptr);
        fclose(file_ptr);

        printf("File %s backed up successfully.\n", files[i].file_name);
    }

    return 0;
}