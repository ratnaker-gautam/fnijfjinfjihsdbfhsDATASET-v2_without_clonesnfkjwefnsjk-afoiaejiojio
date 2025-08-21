//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <time.h>
#include <string.h>

void print_file_metadata(const char *filename) {
    struct stat file_stat;
    
    // Retrieve the file attributes
    if (stat(filename, &file_stat) == -1) {
        perror("Could not get file stats");
        return;
    }

    // Calculate file size in kilobytes
    double file_size_kb = file_stat.st_size / 1024.0;
    
    // Convert last modification time to a readable format
    char mod_time[20];
    strftime(mod_time, sizeof(mod_time), "%Y-%m-%d %H:%M:%S", localtime(&file_stat.st_mtime));

    // Convert last access time to a readable format
    char acc_time[20];
    strftime(acc_time, sizeof(acc_time), "%Y-%m-%d %H:%M:%S", localtime(&file_stat.st_atime));

    // Convert creation time to a readable format (if available)
    char cre_time[20];
    strftime(cre_time, sizeof(cre_time), "%Y-%m-%d %H:%M:%S", localtime(&file_stat.st_ctime));

    // Print the collected metadata
    printf("Metadata for file: %s\n", filename);
    printf("Size: %.2f KB\n", file_size_kb);
    printf("Last Modified: %s\n", mod_time);
    printf("Last Accessed: %s\n", acc_time);
    printf("Creation Time: %s\n", cre_time);
    printf("Owner User ID: %d\n", file_stat.st_uid);
    printf("Owner Group ID: %d\n", file_stat.st_gid);
    printf("File Permissions: ");
    
    // Print file permissions
    printf((file_stat.st_mode & S_IRUSR) ? "r" : "-");
    printf((file_stat.st_mode & S_IWUSR) ? "w" : "-");
    printf((file_stat.st_mode & S_IXUSR) ? "x" : "-");
    printf((file_stat.st_mode & S_IRGRP) ? "r" : "-");
    printf((file_stat.st_mode & S_IWGRP) ? "w" : "-");
    printf((file_stat.st_mode & S_IXGRP) ? "x" : "-");
    printf((file_stat.st_mode & S_IROTH) ? "r" : "-");
    printf((file_stat.st_mode & S_IWOTH) ? "w" : "-");
    printf((file_stat.st_mode & S_IXOTH) ? "x" : "-");
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    printf("Welcome to the C Metadata Extractor!\n");
    printf("========================================\n");

    for (int i = 1; i < argc; i++) {
        print_file_metadata(argv[i]);
        printf("----------------------------------------\n");
    }

    printf("Thank you for using the C Metadata Extractor!\n");
    return EXIT_SUCCESS;
}