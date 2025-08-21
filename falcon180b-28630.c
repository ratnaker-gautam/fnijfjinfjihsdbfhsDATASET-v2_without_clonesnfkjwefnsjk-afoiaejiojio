//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char filename[MAX_LINE_LENGTH];
    char backup_filename[MAX_LINE_LENGTH];
} FileBackup;

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    char *backup_filename = malloc(MAX_LINE_LENGTH);
    sprintf(backup_filename, "%s.bak", filename);

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'\n", filename);
        return 1;
    }

    FileBackup backup = {
       .filename = filename,
       .backup_filename = backup_filename
    };

    backup_file(&backup);

    fclose(file);
    return 0;
}

void backup_file(FileBackup *backup) {
    FILE *file = fopen(backup->filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'\n", backup->filename);
        return;
    }

    FILE *backup_file = fopen(backup->backup_filename, "w");
    if (backup_file == NULL) {
        printf("Error: Could not create backup file '%s'\n", backup->backup_filename);
        fclose(file);
        return;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        fputs(line, backup_file);
    }

    fclose(file);
    fclose(backup_file);
    printf("Backup created for file '%s'\n", backup->filename);
}