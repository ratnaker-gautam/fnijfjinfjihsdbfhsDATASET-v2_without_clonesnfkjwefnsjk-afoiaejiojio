//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct file_backup {
    char name[50];
    char path[100];
    time_t last_backup;
};

void create_backup(struct file_backup *backup, FILE *file) {
    backup->last_backup = time(NULL);
    fprintf(file, "%s %s %ld\n", backup->name, backup->path, backup->last_backup);
}

void read_backup(struct file_backup *backup, FILE *file) {
    char line[100];
    while (fgets(line, 100, file)!= NULL) {
        sscanf(line, "%s %s %ld", backup->name, backup->path, &backup->last_backup);
        printf("%s %s %ld\n", backup->name, backup->path, backup->last_backup);
    }
}

void backup_file(struct file_backup *backup, FILE *file) {
    char name[50];
    char path[100];
    strcpy(name, backup->name);
    strcpy(path, backup->path);
    FILE *backup_file = fopen(path, "a");
    if (backup_file == NULL) {
        printf("Error: Could not open file %s\n", path);
        exit(1);
    }
    fprintf(backup_file, "Backup created on %s\n", ctime(&backup->last_backup));
    fclose(backup_file);
}

int main() {
    FILE *file = fopen("file_backup.txt", "a");
    if (file == NULL) {
        printf("Error: Could not create file_backup.txt\n");
        exit(1);
    }
    struct file_backup backup;
    strcpy(backup.name, "example.txt");
    strcpy(backup.path, "C:\\Users\\UserName\\Documents\\example.txt");
    create_backup(&backup, file);
    read_backup(&backup, file);
    backup_file(&backup, file);
    fclose(file);
    return 0;
}