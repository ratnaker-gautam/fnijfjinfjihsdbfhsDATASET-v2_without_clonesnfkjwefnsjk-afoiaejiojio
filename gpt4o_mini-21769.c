//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <time.h>

#define BUFFER_SIZE 1024
#define MAX_FILES 100

typedef struct {
    char source[256];
    char backup[256];
} FileBackup;

void get_current_time(char *buffer) {
    time_t rawtime;
    struct tm *timeinfo;
    time(&rawtime);
    timeinfo = localtime(&rawtime);
    strftime(buffer, 80, "%Y%m%d%H%M%S", timeinfo);
}

void create_backup_directory(const char *dir_path) {
    struct stat st = {0};
    if (stat(dir_path, &st) == -1) {
        mkdir(dir_path, 0700);
    }
}

void backup_file(const FileBackup *file) {
    FILE *source_fp = fopen(file->source, "rb");
    if (!source_fp) {
        perror("Failed to open source file");
        return;
    }

    FILE *backup_fp = fopen(file->backup, "wb");
    if (!backup_fp) {
        perror("Failed to create backup file");
        fclose(source_fp);
        return;
    }

    char buffer[BUFFER_SIZE];
    size_t bytes;

    while ((bytes = fread(buffer, 1, BUFFER_SIZE, source_fp)) > 0) {
        fwrite(buffer, 1, bytes, backup_fp);
    }

    fclose(source_fp);
    fclose(backup_fp);
    printf("Backup created: %s --> %s\n", file->source, file->backup);
}

void initialize_backups(FileBackup *files) {
    int count = 0;
    char current_time[80];
    get_current_time(current_time);

    // Example files to back up (change paths as needed)
    strcpy(files[count].source, "example.txt");
    snprintf(files[count].backup, sizeof(files[count].backup), "backups/example_%s.txt", current_time);
    count++;

    strcpy(files[count].source, "readme.md");
    snprintf(files[count].backup, sizeof(files[count].backup), "backups/readme_%s.md", current_time);
    count++;

    strcpy(files[count].source, "config.cfg");
    snprintf(files[count].backup, sizeof(files[count].backup), "backups/config_%s.cfg", current_time);
    count++;

    // Only consider up to MAX_FILES
    if (count > MAX_FILES) {
        count = MAX_FILES;
    }

    // Return the number of initialized backups
    // (With use of count or a global variable if needed)
}

int main() {
    create_backup_directory("backups");

    FileBackup files[MAX_FILES];
    initialize_backups(files);

    for (int i = 0; i < MAX_FILES; i++) {
        if (strlen(files[i].source) > 0) {
            backup_file(&files[i]);
        }
    }

    printf("All backups completed.\n");
    return 0;
}