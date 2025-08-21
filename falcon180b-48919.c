//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100

typedef struct {
    char filename[100];
    char backup_filename[100];
    time_t last_modified;
} FileInfo;

int main() {
    FileInfo files[MAX_FILES];
    int num_files = 0;
    char command[100];

    while (1) {
        printf("Enter command (add/list/backup/restore/exit): ");
        scanf("%s", command);

        if (strcmp(command, "add") == 0) {
            if (num_files >= MAX_FILES) {
                printf("Maximum number of files reached.\n");
            } else {
                printf("Enter filename: ");
                scanf("%s", files[num_files].filename);
                strcpy(files[num_files].backup_filename, files[num_files].filename);
                strcat(files[num_files].backup_filename, ".bak");
                files[num_files].last_modified = time(NULL);
                num_files++;
            }
        } else if (strcmp(command, "list") == 0) {
            printf("List of files:\n");
            for (int i = 0; i < num_files; i++) {
                printf("%s -> %s\n", files[i].filename, files[i].backup_filename);
            }
        } else if (strcmp(command, "backup") == 0) {
            for (int i = 0; i < num_files; i++) {
                if (files[i].last_modified!= 0 && difftime(time(NULL), files[i].last_modified) > 3600) {
                    printf("Backing up %s...\n", files[i].filename);
                    rename(files[i].filename, files[i].backup_filename);
                    rename(files[i].backup_filename, files[i].filename);
                    files[i].last_modified = time(NULL);
                }
            }
        } else if (strcmp(command, "restore") == 0) {
            for (int i = 0; i < num_files; i++) {
                if (strcmp(files[i].filename, files[i].backup_filename)!= 0) {
                    printf("Restoring %s...\n", files[i].filename);
                    rename(files[i].filename, files[i].backup_filename);
                    rename(files[i].backup_filename, files[i].filename);
                    files[i].last_modified = time(NULL);
                }
            }
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}