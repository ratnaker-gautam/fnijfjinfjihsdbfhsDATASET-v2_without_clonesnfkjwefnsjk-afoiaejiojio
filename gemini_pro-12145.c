//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <time.h>

#define BACKUP_DIR "/tmp/backups"
#define MAX_BACKUP_AGE 30 // in days

// Function to get the current time as a string
char *get_current_time() {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    char *time_str = malloc(26);
    strftime(time_str, 26, "%Y-%m-%d_%H-%M-%S", tm);
    return time_str;
}

// Function to create a directory
int create_directory(char *path) {
    int status = mkdir(path, 0755);
    if (status == 0) {
        printf("Created directory: %s\n", path);
    } else {
        printf("Error creating directory: %s\n", path);
    }
    return status;
}

// Function to copy a file
int copy_file(char *src, char *dst) {
    FILE *src_file = fopen(src, "r");
    if (src_file == NULL) {
        printf("Error opening source file: %s\n", src);
        return -1;
    }
    FILE *dst_file = fopen(dst, "w");
    if (dst_file == NULL) {
        printf("Error opening destination file: %s\n", dst);
        fclose(src_file);
        return -1;
    }
    char buffer[1024];
    while (!feof(src_file)) {
        int bytes_read = fread(buffer, 1, 1024, src_file);
        fwrite(buffer, 1, bytes_read, dst_file);
    }
    fclose(src_file);
    fclose(dst_file);
    printf("Copied file: %s to %s\n", src, dst);
    return 0;
}

// Function to delete a file
int delete_file(char *path) {
    int status = remove(path);
    if (status == 0) {
        printf("Deleted file: %s\n", path);
    } else {
        printf("Error deleting file: %s\n", path);
    }
    return status;
}

// Function to delete old backups
int delete_old_backups() {
    DIR *dir = opendir(BACKUP_DIR);
    if (dir == NULL) {
        printf("Error opening backup directory: %s\n", BACKUP_DIR);
        return -1;
    }
    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_type == DT_REG) {
            char *path = malloc(strlen(BACKUP_DIR) + strlen(entry->d_name) + 1);
            sprintf(path, "%s/%s", BACKUP_DIR, entry->d_name);
            struct stat file_stats;
            if (stat(path, &file_stats) == 0) {
                time_t file_age = time(NULL) - file_stats.st_mtime;
                if (file_age > MAX_BACKUP_AGE * 86400) {
                    delete_file(path);
                }
            }
            free(path);
        }
    }
    closedir(dir);
    return 0;
}

int main() {
    // Create the backup directory if it doesn't exist
    create_directory(BACKUP_DIR);

    // Get the current time
    char *time_str = get_current_time();

    // Create a directory for the backup
    char *backup_dir = malloc(strlen(BACKUP_DIR) + strlen(time_str) + 1);
    sprintf(backup_dir, "%s/%s", BACKUP_DIR, time_str);
    create_directory(backup_dir);

    // Copy the files to the backup directory
    DIR *dir = opendir(".");
    if (dir == NULL) {
        printf("Error opening current directory\n");
        return -1;
    }
    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_type == DT_REG) {
            char *src = malloc(strlen(entry->d_name) + 1);
            sprintf(src, "%s", entry->d_name);
            char *dst = malloc(strlen(backup_dir) + strlen(entry->d_name) + 1);
            sprintf(dst, "%s/%s", backup_dir, entry->d_name);
            copy_file(src, dst);
            free(src);
            free(dst);
        }
    }
    closedir(dir);

    // Delete old backups
    delete_old_backups();

    // Free the memory
    free(time_str);
    free(backup_dir);

    return 0;
}