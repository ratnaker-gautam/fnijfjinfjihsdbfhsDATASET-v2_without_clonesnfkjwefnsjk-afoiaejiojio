//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_BACKUP_FILES 10

typedef struct {
    char filename[MAX_LINE_LENGTH];
    time_t mtime;
} BackupFile;

void backup_file(char* filename) {
    FILE* backup_file = fopen(filename, "rb");
    if (backup_file == NULL) {
        printf("Error: Could not open file %s for backup.\n", filename);
        return;
    }

    BackupFile* backup = malloc(sizeof(BackupFile));
    strcpy(backup->filename, filename);
    backup->mtime = time(NULL);

    FILE* backup_index_file = fopen("backup_index.txt", "ab");
    if (backup_index_file == NULL) {
        printf("Error: Could not open backup index file.\n");
        free(backup);
        fclose(backup_file);
        return;
    }

    fprintf(backup_index_file, "%s\t%ld\n", backup->filename, backup->mtime);
    fclose(backup_index_file);

    char buffer[MAX_LINE_LENGTH];
    while (fgets(buffer, MAX_LINE_LENGTH, backup_file)!= NULL) {
        fputs(buffer, stdout);
    }

    fclose(backup_file);
    free(backup);
}

void restore_file(char* filename) {
    FILE* backup_index_file = fopen("backup_index.txt", "r");
    if (backup_index_file == NULL) {
        printf("Error: Could not open backup index file.\n");
        return;
    }

    char buffer[MAX_LINE_LENGTH];
    while (fgets(buffer, MAX_LINE_LENGTH, backup_index_file)!= NULL) {
        char* token = strtok(buffer, "\t");
        BackupFile* backup = malloc(sizeof(BackupFile));
        strcpy(backup->filename, token);
        backup->mtime = strtol(strtok(NULL, "\n"), NULL, 10);

        if (strcmp(filename, backup->filename) == 0) {
            printf("Restoring file %s...\n", filename);

            FILE* backup_file = fopen(backup->filename, "rb");
            if (backup_file == NULL) {
                printf("Error: Could not open backup file.\n");
                free(backup);
                fclose(backup_index_file);
                return;
            }

            char* line = NULL;
            size_t line_size = 0;

            while ((getline(&line, &line_size, backup_file))!= -1) {
                printf("%s", line);
            }

            free(line);
            fclose(backup_file);

            remove(backup->filename);
            free(backup);

            fclose(backup_index_file);
            return;
        }
    }

    fclose(backup_index_file);
}

int main(int argc, char** argv) {
    if (argc < 3) {
        printf("Usage: %s [backup|restore] [filename]\n", argv[0]);
        return 1;
    }

    char* operation = argv[1];
    char* filename = argv[2];

    if (strcmp(operation, "backup") == 0) {
        backup_file(filename);
    } else if (strcmp(operation, "restore") == 0) {
        restore_file(filename);
    } else {
        printf("Error: Invalid operation.\n");
        return 1;
    }

    return 0;
}