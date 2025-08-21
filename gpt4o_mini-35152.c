//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define FILENAME_LEN 255
#define BACKUP_DIR "dream_backups/"

#define MAX_FILES 10
#define BUFFER_SIZE 1024

void create_backup_directory() {
    char command[50];
    sprintf(command, "mkdir -p %s", BACKUP_DIR);
    system(command);
}

void surreal_name(char *original, char *backup) {
    char *suffix = "in_another_world";
    
    // Transform the original filename to include a surreal aspect.
    char *dot = strrchr(original, '.');
    if (dot) {
        *dot = '\0'; // Remove the file extension for now.
    }
    
    // Create a backup name with the surreal twist.
    snprintf(backup, FILENAME_LEN, "%s_%s%s", original, suffix, (dot ? dot : ""));
}

void backup_file(const char *filename) {
    char backup_filename[FILENAME_LEN];
    surreal_name((char *)filename, backup_filename);
    
    FILE *original = fopen(filename, "rb");
    if (!original) {
        printf("Error: Cannot open %s in this realm...\n", filename);
        return;
    }
    
    FILE *backup = fopen(backup_filename, "wb");
    if (!backup) {
        printf("Error: Cannot create backup in dormitory of silence...\n");
        fclose(original);
        return;
    }
    
    char buffer[BUFFER_SIZE];
    size_t bytes_read;
    
    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, original)) > 0) {
        fwrite(buffer, 1, bytes_read, backup);
    }
    
    printf("Dreamscape Backup Complete: %s into %s\n", filename, backup_filename);
    
    fclose(original);
    fclose(backup);
}

void log_backup(const char *filename) {
    FILE *log = fopen("backup_log.txt", "a");
    if (!log) {
        printf("Error: Cannot open the book of memories...\n");
        return;
    }
    
    time_t now;
    time(&now);
    fprintf(log, "Backed up: %s at %s", filename, ctime(&now));
    
    fclose(log);
}

void list_files() {
    FILE *file = popen("ls", "r");
    char buffer[FILENAME_LEN];
    
    if (file == NULL) {
        printf("Error: Cannot see the echoes of the world...\n");
        return;
    }
    
    printf("Files available for backup:\n");
    while (fgets(buffer, sizeof(buffer), file)) {
        printf("- %s", buffer);
    }
    
    pclose(file);
}

int main() {
    create_backup_directory();
    list_files();
    
    char *files_to_backup[MAX_FILES];
    char filename[FILENAME_LEN];
    int count = 0;

    while (count < MAX_FILES) {
        printf("Enter the filename to backup (or type 'done' to exit): ");
        fgets(filename, sizeof(filename), stdin);
        filename[strcspn(filename, "\n")] = 0; // Remove newline character
        
        if (strcmp(filename, "done") == 0) {
            break;
        }
        
        files_to_backup[count] = strdup(filename);
        backup_file(filename);
        log_backup(filename);
        count++;
    }
    
    printf("Your files have been safely stored in the void of backups.\n");
    
    // Free up allocated memory
    for (int i = 0; i < count; i++) {
        free(files_to_backup[i]);
    }
    
    return 0;
}