//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LEN 256

typedef struct {
    char filename[MAX_FILE_NAME_LEN];
    char backup_filename[MAX_FILE_NAME_LEN];
    time_t timestamp;
} backup_file_t;

int backup_file(const char *filename) {
    backup_file_t backup_file;
    strcpy(backup_file.filename, filename);

    // Generate backup filename by appending timestamp
    time_t now = time(NULL);
    struct tm *tm_now = localtime(&now);
    strftime(backup_file.backup_filename, MAX_FILE_NAME_LEN, "%Y%m%d%H%M%S", tm_now);

    // Create backup file
    FILE *backup_fp = fopen(backup_file.backup_filename, "w");
    if (backup_fp == NULL) {
        printf("Error: Could not create backup file %s\n", backup_file.backup_filename);
        return 1;
    }

    // Copy original file to backup file
    FILE *fp = fopen(backup_file.filename, "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s for reading\n", backup_file.filename);
        fclose(backup_fp);
        return 1;
    }

    char ch;
    while ((ch = fgetc(fp))!= EOF) {
        fputc(ch, backup_fp);
    }

    fclose(fp);
    fclose(backup_fp);

    printf("Backup file created: %s\n", backup_file.backup_filename);
    return 0;
}

int restore_file(const char *filename) {
    backup_file_t backup_file;
    strcpy(backup_file.filename, filename);

    // Generate backup filename by appending timestamp
    time_t now = time(NULL);
    struct tm *tm_now = localtime(&now);
    strftime(backup_file.backup_filename, MAX_FILE_NAME_LEN, "%Y%m%d%H%M%S", tm_now);

    // Open backup file
    FILE *backup_fp = fopen(backup_file.backup_filename, "r");
    if (backup_fp == NULL) {
        printf("Error: Could not open backup file %s\n", backup_file.backup_filename);
        return 1;
    }

    // Open original file for writing
    FILE *fp = fopen(backup_file.filename, "w");
    if (fp == NULL) {
        printf("Error: Could not open file %s for writing\n", backup_file.filename);
        fclose(backup_fp);
        return 1;
    }

    char ch;
    while ((ch = fgetc(backup_fp))!= EOF) {
        fputc(ch, fp);
    }

    fclose(backup_fp);
    fclose(fp);

    printf("File restored: %s\n", backup_file.filename);
    return 0;
}

int main() {
    char filename[MAX_FILE_NAME_LEN];
    printf("Enter filename to backup or restore: ");
    scanf("%s", filename);

    if (strcmp(filename, "backup") == 0) {
        backup_file(filename);
    } else if (strcmp(filename, "restore") == 0) {
        restore_file(filename);
    } else {
        printf("Invalid option\n");
        return 1;
    }

    return 0;
}