//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <dirent.h>
#include <sys/stat.h>

// Seriously, you want a file backup system?
int main(int argc, char *argv[]) {
    if (argc < 4) {
        printf("What the heck? You didn't give me enough arguments!\n");
        printf("Usage: %s <source directory> <destination directory> <backup interval>\n", argv[0]);
        return 1;
    }

    // Get the source and destination directories
    char *source_dir = argv[1];
    char *dest_dir = argv[2];

    // Get the backup interval
    int interval = atoi(argv[3]);
    if (interval <= 0) {
        printf("Dude, you're kidding me, right? You want to backup every %d minutes?\n", interval);
        return 1;
    }

    // Create the destination directory if it doesn't exist
    struct stat st;
    if (stat(dest_dir, &st) == -1) {
        if (mkdir(dest_dir, 0755) == -1) {
            printf("Oops, couldn't create the destination directory %s!\n", dest_dir);
            return 1;
        }
    }

    // Get the current time
    time_t now = time(NULL);

    // Wait for the backup interval to pass
    while (difftime(time(NULL), now) < interval * 60) {
        // Sleep for 1 second
        sleep(1);
    }

    // Backup the files
    backup_files(source_dir, dest_dir);

    // Repeat forever
    while (1) {
        // Get the current time
        now = time(NULL);

        // Wait for the backup interval to pass
        while (difftime(time(NULL), now) < interval * 60) {
            // Sleep for 1 second
            sleep(1);
        }

        // Backup the files
        backup_files(source_dir, dest_dir);
    }

    return 0;
}

// Backup the files
void backup_files(char *source_dir, char *dest_dir) {
    // Open the source directory
    DIR *source_dp = opendir(source_dir);
    if (source_dp == NULL) {
        printf("Holy moly! Couldn't open the source directory %s!\n", source_dir);
        return;
    }

    // Open the destination directory
    DIR *dest_dp = opendir(dest_dir);
    if (dest_dp == NULL) {
        printf("What the heck? Couldn't open the destination directory %s!\n", dest_dir);
        return;
    }

    // Read the source directory
    struct dirent *source_ent;
    while ((source_ent = readdir(source_dp)) != NULL) {
        // Skip hidden files
        if (source_ent->d_name[0] == '.') {
            continue;
        }

        // Get the source file path
        char source_file[256];
        snprintf(source_file, sizeof(source_file), "%s/%s", source_dir, source_ent->d_name);

        // Get the destination file path
        char dest_file[256];
        snprintf(dest_file, sizeof(dest_file), "%s/%s", dest_dir, source_ent->d_name);

        // Copy the file
        if (copy_file(source_file, dest_file) != 0) {
            printf("Uh oh! Couldn't copy the file %s to %s!\n", source_file, dest_file);
        }
    }

    // Close the source directory
    closedir(source_dp);

    // Close the destination directory
    closedir(dest_dp);
}

// Copy the file
int copy_file(char *source_file, char *dest_file) {
    // Open the source file
    FILE *source_fp = fopen(source_file, "rb");
    if (source_fp == NULL) {
        return -1;
    }

    // Open the destination file
    FILE *dest_fp = fopen(dest_file, "wb");
    if (dest_fp == NULL) {
        fclose(source_fp);
        return -1;
    }

    // Copy the file
    char buffer[1024];
    size_t bytes_read;
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), source_fp)) > 0) {
        fwrite(buffer, 1, bytes_read, dest_fp);
    }

    // Close the source file
    fclose(source_fp);

    // Close the destination file
    fclose(dest_fp);

    return 0;
}