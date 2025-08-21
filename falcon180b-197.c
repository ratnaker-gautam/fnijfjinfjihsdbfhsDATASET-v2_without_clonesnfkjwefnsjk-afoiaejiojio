//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>

#define MAX_PATH 256
#define BACKUP_DIR "backup"
#define MAX_BACKUP_FILES 10

typedef struct {
    char original_path[MAX_PATH];
    char backup_path[MAX_PATH];
    time_t timestamp;
} BackupFile;

BackupFile backup_files[MAX_BACKUP_FILES];
int num_backup_files = 0;

void add_backup_file(char* original_path, char* backup_path) {
    if (num_backup_files >= MAX_BACKUP_FILES) {
        printf("Error: Maximum number of backup files reached.\n");
        return;
    }

    strcpy(backup_files[num_backup_files].original_path, original_path);
    strcpy(backup_files[num_backup_files].backup_path, backup_path);
    backup_files[num_backup_files].timestamp = time(NULL);

    num_backup_files++;
}

void print_backup_files() {
    printf("Backup Files:\n");
    for (int i = 0; i < num_backup_files; i++) {
        printf("%s -> %s (%ld)\n", backup_files[i].original_path, backup_files[i].backup_path, backup_files[i].timestamp);
    }
}

int compare_timestamps(const void* a, const void* b) {
    BackupFile* file1 = (BackupFile*)a;
    BackupFile* file2 = (BackupFile*)b;

    return difftime(file2->timestamp, file1->timestamp);
}

void sort_backup_files() {
    qsort(backup_files, num_backup_files, sizeof(BackupFile), compare_timestamps);
}

int main() {
    DIR* dir;
    struct dirent* ent;

    if ((dir = opendir("."))!= NULL) {
        while ((ent = readdir(dir))!= NULL) {
            if (strcmp(ent->d_name, ".")!= 0 && strcmp(ent->d_name, "..")!= 0) {
                char original_path[MAX_PATH];
                sprintf(original_path, "%s/%s", getcwd(NULL), ent->d_name);

                char backup_path[MAX_PATH];
                sprintf(backup_path, "%s/%s.bak", getcwd(NULL), ent->d_name);

                add_backup_file(original_path, backup_path);
            }
        }

        closedir(dir);
    } else {
        perror("");
        exit(EXIT_FAILURE);
    }

    sort_backup_files();
    print_backup_files();

    return 0;
}