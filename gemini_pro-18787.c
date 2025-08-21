//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#define BUFSZ 4096
#define MAX_BACKUPS 10

// Function to get the current time as a string
char *get_time() {
    time_t rawtime;
    struct tm *timeinfo;
    char *time_str;

    time(&rawtime);
    timeinfo = localtime(&rawtime);
    time_str = asctime(timeinfo);

    return time_str;
}

// Function to create a directory
int create_directory(char *dirname) {
    if (mkdir(dirname, S_IRWXU | S_IRWXG | S_IROTH | S_IXOTH) == -1) {
        perror("Error creating directory");
        return 1;
    }
    return 0;
}

// Function to copy a file
int copy_file(char *src, char *dst) {
    FILE *src_fp, *dst_fp;
    char buf[BUFSZ];
    size_t n;

    src_fp = fopen(src, "rb");
    if (!src_fp) {
        perror("Error opening source file");
        return 1;
    }

    dst_fp = fopen(dst, "wb");
    if (!dst_fp) {
        perror("Error opening destination file");
        fclose(src_fp);
        return 1;
    }

    while ((n = fread(buf, 1, BUFSZ, src_fp)) > 0) {
        fwrite(buf, 1, n, dst_fp);
    }

    fclose(src_fp);
    fclose(dst_fp);

    return 0;
}

// Function to backup a file
int backup_file(char *filename) {
    char *backup_dir = "backups";
    char *backup_path;
    char *time_str;
    int err;

    // Create the backups directory if it doesn't exist
    if (access(backup_dir, F_OK) == -1) {
        if (create_directory(backup_dir) != 0) {
            return 1;
        }
    }

    // Get the current time as a string
    time_str = get_time();

    // Create the backup path
    backup_path = malloc(strlen(backup_dir) + strlen(filename) + strlen(time_str) + 1);
    if (!backup_path) {
        perror("Error allocating memory for backup path");
        return 1;
    }
    sprintf(backup_path, "%s/%s-%s", backup_dir, filename, time_str);

    // Copy the file to the backup path
    err = copy_file(filename, backup_path);
    free(backup_path);
    return err;
}

// Function to delete old backups
int delete_old_backups(char *dir) {
    DIR *dp;
    struct dirent *ep;
    struct stat statbuf;
    time_t cutoff;

    dp = opendir(dir);
    if (!dp) {
        perror("Error opening backups directory");
        return 1;
    }

    // Get the current time minus the maximum backup age
    cutoff = time(NULL) - (MAX_BACKUPS * 86400);

    // Iterate through the files in the backups directory
    while ((ep = readdir(dp)) != NULL) {
        if (strcmp(ep->d_name, ".") == 0 || strcmp(ep->d_name, "..") == 0) {
            continue;
        }

        // Get the file's stats
        stat(ep->d_name, &statbuf);

        // If the file is older than the cutoff, delete it
        if (statbuf.st_mtime < cutoff) {
            if (unlink(ep->d_name) == -1) {
                perror("Error deleting old backup");
                closedir(dp);
                return 1;
            }
        }
    }

    closedir(dp);
    return 0;
}

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file1> <file2> ...\n", argv[0]);
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        if (backup_file(argv[i]) != 0) {
            return 1;
        }
    }

    if (delete_old_backups("backups") != 0) {
        return 1;
    }

    printf("Files backed up successfully.\n");
    return 0;
}