//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: thoughtful
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<dirent.h>
#include<sys/stat.h>
#include<unistd.h>

// Function to compare two files for equality
int compare_files(char *file1, char *file2) {
    FILE *fp1, *fp2;
    char ch1, ch2;
    int result = 0;

    fp1 = fopen(file1, "r");
    fp2 = fopen(file2, "r");

    if (fp1 == NULL || fp2 == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while ((ch1 = fgetc(fp1))!= EOF && (ch2 = fgetc(fp2))!= EOF) {
        if (ch1!= ch2) {
            result = 1;
            break;
        }
    }

    fclose(fp1);
    fclose(fp2);

    return result;
}

// Function to synchronize files between two directories
void sync_files(char *src_dir, char *dest_dir) {
    DIR *dp;
    struct dirent *dirp;
    char src_file[100], dest_file[200];

    dp = opendir(src_dir);

    if (dp == NULL) {
        printf("Error opening source directory\n");
        exit(1);
    }

    while ((dirp = readdir(dp))!= NULL) {
        if (dirp->d_type == 4) {
            strcpy(src_file, src_dir);
            strcat(src_file, "/");
            strcat(src_file, dirp->d_name);

            strcpy(dest_file, dest_dir);
            strcat(dest_file, "/");
            strcat(dest_file, dirp->d_name);

            if (compare_files(src_file, dest_file) == 1) {
                printf("Copying %s to %s\n", src_file, dest_file);
                copy_file(src_file, dest_file);
            }
        }
    }

    closedir(dp);
}

// Function to copy a file from source to destination
void copy_file(char *src_file, char *dest_file) {
    FILE *fs, *fd;
    char ch;

    fs = fopen(src_file, "r");
    fd = fopen(dest_file, "w");

    if (fs == NULL || fd == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while ((ch = fgetc(fs))!= EOF) {
        fputc(ch, fd);
    }

    fclose(fs);
    fclose(fd);
}

int main() {
    char src_dir[100], dest_dir[100];

    printf("Enter source directory: ");
    scanf("%s", src_dir);

    printf("Enter destination directory: ");
    scanf("%s", dest_dir);

    sync_files(src_dir, dest_dir);

    return 0;
}