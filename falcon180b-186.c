//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>

// Function to compare two files
int compare_files(char *file1, char *file2) {
    FILE *fp1, *fp2;
    char ch1, ch2;
    int flag = 0;

    // Open files for reading
    fp1 = fopen(file1, "r");
    fp2 = fopen(file2, "r");

    // Check if files are opened successfully
    if (fp1 == NULL || fp2 == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    // Compare the contents of the files
    while ((ch1 = fgetc(fp1)) == (ch2 = fgetc(fp2))) {
        if (ch1 == EOF) {
            flag = 1;
            break;
        }
    }

    // Close the files
    fclose(fp1);
    fclose(fp2);

    // Return 1 if files are equal, 0 otherwise
    return flag;
}

// Function to synchronize files
void sync_files(char *source_dir, char *dest_dir) {
    DIR *dp;
    struct dirent *dirp;
    char source_file[256], dest_file[256];

    // Open source and destination directories
    dp = opendir(source_dir);
    if (dp == NULL) {
        printf("Error opening source directory\n");
        exit(1);
    }

    mkdir(dest_dir, 0777);

    // Loop through files in source directory
    while ((dirp = readdir(dp))!= NULL) {
        strcpy(source_file, source_dir);
        strcat(source_file, "/");
        strcat(source_file, dirp->d_name);

        // Check if file is a regular file
        if (dirp->d_type == 8) {
            strcpy(dest_file, dest_dir);
            strcat(dest_file, "/");
            strcat(dest_file, dirp->d_name);

            // Compare files in source and destination directories
            if (compare_files(source_file, dest_file) == 0) {
                // Copy file from source to destination directory
                copy_file(source_file, dest_file);
            }
        }
    }

    // Close directories
    closedir(dp);
}

// Function to copy a file
void copy_file(char *source, char *dest) {
    FILE *fp1, *fp2;
    char ch;

    // Open files for reading and writing
    fp1 = fopen(source, "r");
    fp2 = fopen(dest, "w");

    // Check if files are opened successfully
    if (fp1 == NULL || fp2 == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    // Copy the contents of the file
    while ((ch = fgetc(fp1))!= EOF) {
        fputc(ch, fp2);
    }

    // Close the files
    fclose(fp1);
    fclose(fp2);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc!= 4) {
        printf("Usage:./program source_directory destination_directory\n");
        exit(1);
    }

    // Call sync_files function
    sync_files(argv[1], argv[2]);

    return 0;
}