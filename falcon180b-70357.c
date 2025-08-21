//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define MAX_FILE_SIZE 1000000 // Maximum file size in bytes

typedef struct {
    char filename[50];
    int filesize;
    FILE *file;
} File;

void backup_file(File *file) {
    char backup_filename[50];
    strcpy(backup_filename, file->filename);
    strcat(backup_filename, ".bak");
    
    FILE *backup_file = fopen(backup_filename, "wb");
    if (backup_file == NULL) {
        printf("Error creating backup file %s\n", backup_filename);
        exit(1);
    }
    
    char buffer[1024];
    int bytes_read;
    while ((bytes_read = fread(buffer, 1, 1024, file->file)) > 0) {
        fwrite(buffer, 1, bytes_read, backup_file);
    }
    
    fclose(backup_file);
    printf("Backup of %s created\n", file->filename);
}

int main() {
    int num_files;
    printf("Enter the number of files to backup: ");
    scanf("%d", &num_files);
    
    File files[num_files];
    
    for (int i = 0; i < num_files; i++) {
        printf("Enter the filename for file %d: ", i+1);
        scanf("%s", files[i].filename);
        
        files[i].file = fopen(files[i].filename, "rb");
        if (files[i].file == NULL) {
            printf("Error opening file %s\n", files[i].filename);
            exit(1);
        }
        
        fseek(files[i].file, 0, SEEK_END);
        files[i].filesize = ftell(files[i].file);
        rewind(files[i].file);
    }
    
    printf("Backup started...\n");
    for (int i = 0; i < num_files; i++) {
        backup_file(&files[i]);
    }
    
    printf("Backup completed successfully!\n");
    return 0;
}