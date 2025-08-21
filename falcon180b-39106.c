//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024

typedef struct {
    char *filename;
    char *backup_filename;
} FileBackup;

void create_backup_filename(char *filename, char *backup_filename) {
    strcpy(backup_filename, filename);
    strcat(backup_filename, ".bak");
}

int backup_file(char *filename, char *backup_filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s for reading.\n", filename);
        return 1;
    }

    FILE *backup_file = fopen(backup_filename, "w");
    if (backup_file == NULL) {
        printf("Error: could not open file %s for writing.\n", backup_filename);
        fclose(file);
        return 1;
    }

    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        fputs(line, backup_file);
    }

    fclose(file);
    fclose(backup_file);

    printf("File %s backed up to %s.\n", filename, backup_filename);
    return 0;
}

int main() {
    char filename[MAX_LINE_SIZE];
    printf("Enter the name of the file to backup: ");
    fgets(filename, MAX_LINE_SIZE, stdin);
    filename[strcspn(filename, "\n")] = '\0';

    char backup_filename[MAX_LINE_SIZE];
    create_backup_filename(filename, backup_filename);

    backup_file(filename, backup_filename);

    return 0;
}