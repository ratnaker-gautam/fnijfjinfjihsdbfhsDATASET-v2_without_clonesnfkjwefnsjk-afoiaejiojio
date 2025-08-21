//GEMINI-pro DATASET v1.0 Category: Disk space analyzer ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

// Define the maximum length of a file path
#define MAX_PATH_LENGTH 1024

// Define the maximum number of files to analyze
#define MAX_FILES 10000

// Define the structure of a file
typedef struct {
    char path[MAX_PATH_LENGTH];
    long size;
} File;

// Define the structure of a directory
typedef struct {
    char path[MAX_PATH_LENGTH];
    long size;
    int num_files;
    File files[MAX_FILES];
} Directory;

// Define the function to compare files by size
int compare_files_by_size(const void *a, const void *b) {
    const File *file1 = (const File *)a;
    const File *file2 = (const File *)b;

    return file2->size - file1->size;
}

// Define the function to analyze a directory
void analyze_directory(char *path, Directory *directory) {
    // Open the directory
    DIR *dir = opendir(path);

    // Check if the directory was opened successfully
    if (dir == NULL) {
        perror("opendir");
        return;
    }

    // Initialize the directory's size and number of files
    directory->size = 0;
    directory->num_files = 0;

    // Read the directory's entries
    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        // Skip the current directory and parent directory
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        // Get the full path of the entry
        char full_path[MAX_PATH_LENGTH];
        snprintf(full_path, MAX_PATH_LENGTH, "%s/%s", path, entry->d_name);

        // Get the file's size
        struct stat statbuf;
        if (stat(full_path, &statbuf) == -1) {
            perror("stat");
            continue;
        }

        // Add the file's size to the directory's size
        directory->size += statbuf.st_size;

        // If the entry is a file, add it to the directory's files array
        if (S_ISREG(statbuf.st_mode)) {
            strcpy(directory->files[directory->num_files].path, full_path);
            directory->files[directory->num_files].size = statbuf.st_size;
            directory->num_files++;
        }
    }

    // Close the directory
    closedir(dir);

    // Sort the directory's files by size
    qsort(directory->files, directory->num_files, sizeof(File), compare_files_by_size);
}

// Define the function to print the analysis results
void print_analysis_results(Directory *directories, int num_directories) {
    // Print the total size of all the directories
    long total_size = 0;
    for (int i = 0; i < num_directories; i++) {
        total_size += directories[i].size;
    }

    printf("Total size of all directories: %ld bytes\n", total_size);

    // Print the size of each directory
    for (int i = 0; i < num_directories; i++) {
        printf("Directory: %s\n", directories[i].path);
        printf("Size: %ld bytes\n", directories[i].size);
        printf("Number of files: %d\n", directories[i].num_files);

        // Print the size of each file in the directory
        for (int j = 0; j < directories[i].num_files; j++) {
            printf("File: %s\n", directories[i].files[j].path);
            printf("Size: %ld bytes\n", directories[i].files[j].size);
        }

        printf("\n");
    }
}

// Define the main function
int main(int argc, char *argv[]) {
    // Check if the user has specified a directory to analyze
    if (argc < 2) {
        printf("Usage: %s <directory>\n", argv[0]);
        return 1;
    }

    // Get the directory to analyze
    char *directory_path = argv[1];

    // Create an array to store the directories
    Directory directories[MAX_FILES];

    // Initialize the number of directories
    int num_directories = 0;

    // Analyze the directory
    analyze_directory(directory_path, &directories[num_directories]);

    // Increment the number of directories
    num_directories++;

    // Print the analysis results
    print_analysis_results(directories, num_directories);

    return 0;
}