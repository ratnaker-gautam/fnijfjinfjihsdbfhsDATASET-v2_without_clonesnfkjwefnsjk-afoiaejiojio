//Code Llama-13B DATASET v1.0 Category: File Synchronizer ; Style: real-life
/*
 * File Synchronizer Example Program
 *
 * This program demonstrates how to synchronize files between two directories.
 * It takes two command line arguments: the source directory and the destination directory.
 * The program will copy all files from the source directory to the destination directory,
 * overwriting any existing files with the same name.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    // Check if the correct number of command line arguments are provided
    if (argc != 3) {
        printf("Usage: %s <source directory> <destination directory>\n", argv[0]);
        return 1;
    }

    // Get the source and destination directories from the command line arguments
    char *src_dir = argv[1];
    char *dst_dir = argv[2];

    // Open the source directory
    DIR *src_dp;
    if ((src_dp = opendir(src_dir)) == NULL) {
        fprintf(stderr, "Error opening source directory: %s\n", strerror(errno));
        return 1;
    }

    // Open the destination directory
    DIR *dst_dp;
    if ((dst_dp = opendir(dst_dir)) == NULL) {
        fprintf(stderr, "Error opening destination directory: %s\n", strerror(errno));
        closedir(src_dp);
        return 1;
    }

    // Loop through each file in the source directory
    struct dirent *src_ent;
    while ((src_ent = readdir(src_dp)) != NULL) {
        // Skip the current and parent directories
        if (!strcmp(src_ent->d_name, ".") || !strcmp(src_ent->d_name, "..")) {
            continue;
        }

        // Get the full path of the source file
        char *src_file = malloc(strlen(src_dir) + strlen(src_ent->d_name) + 2);
        sprintf(src_file, "%s/%s", src_dir, src_ent->d_name);

        // Get the full path of the destination file
        char *dst_file = malloc(strlen(dst_dir) + strlen(src_ent->d_name) + 2);
        sprintf(dst_file, "%s/%s", dst_dir, src_ent->d_name);

        // Copy the file
        copy_file(src_file, dst_file);

        // Free the memory allocated for the file paths
        free(src_file);
        free(dst_file);
    }

    // Close the source and destination directories
    closedir(src_dp);
    closedir(dst_dp);

    return 0;
}

void copy_file(char *src_file, char *dst_file) {
    // Open the source file
    FILE *src_fp;
    if ((src_fp = fopen(src_file, "r")) == NULL) {
        fprintf(stderr, "Error opening source file: %s\n", strerror(errno));
        return;
    }

    // Open the destination file
    FILE *dst_fp;
    if ((dst_fp = fopen(dst_file, "w")) == NULL) {
        fprintf(stderr, "Error opening destination file: %s\n", strerror(errno));
        fclose(src_fp);
        return;
    }

    // Copy the file
    char buffer[4096];
    size_t bytes_read;
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), src_fp)) > 0) {
        fwrite(buffer, 1, bytes_read, dst_fp);
    }

    // Close the source and destination files
    fclose(src_fp);
    fclose(dst_fp);
}