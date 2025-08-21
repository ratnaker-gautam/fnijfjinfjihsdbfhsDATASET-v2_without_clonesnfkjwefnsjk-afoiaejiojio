//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FILE_SIZE 1024
#define MAX_NUM_FILES 10

typedef struct {
    char name[MAX_FILE_SIZE];
    time_t timestamp;
    char contents[MAX_FILE_SIZE];
} File;

void backup_file(File *file) {
    FILE *fp = fopen(file->name, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return;
    }

    char backup_filename[MAX_FILE_SIZE];
    sprintf(backup_filename, "%s.bak", file->name);

    FILE *fp_bak = fopen(backup_filename, "w");
    if (fp_bak == NULL) {
        perror("Error opening backup file");
        return;
    }

    char line[MAX_FILE_SIZE];
    while (fgets(line, MAX_FILE_SIZE, fp) != NULL) {
        fputs(line, fp_bak);
    }

    fclose(fp);
    fclose(fp_bak);

    file->timestamp = time(NULL);
}

int main() {
    File files[MAX_NUM_FILES];

    // Initialize the file array
    for (int i = 0; i < MAX_NUM_FILES; i++) {
        strcpy(files[i].name, "");
        files[i].timestamp = 0;
        strcpy(files[i].contents, "");
    }

    // Get the current time
    time_t current_time = time(NULL);

    // Loop through the files and back up any files that have been modified since the last backup
    for (int i = 0; i < MAX_NUM_FILES; i++) {
        if (files[i].timestamp < current_time) {
            backup_file(&files[i]);
        }
    }

    return 0;
}