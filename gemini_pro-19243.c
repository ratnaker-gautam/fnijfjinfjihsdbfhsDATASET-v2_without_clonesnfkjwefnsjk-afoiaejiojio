//GEMINI-pro DATASET v1.0 Category: Disk space analyzer ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char *path;
    long long size;
} file_info;

// Function to compare file sizes
int compare_file_sizes(const void *a, const void *b) {
    file_info *file_a = (file_info *)a;
    file_info *file_b = (file_info *)b;
    return file_b->size - file_a->size;
}

// Function to print file information
void print_file_info(file_info *file) {
    printf("%20lld %s\n", file->size, file->path);
}

// Function to analyze disk space
void analyze_disk_space(char *path) {
    FILE *fd;
    char line[1024];
    char *token;
    char *tokens[3];
    long long total_size = 0;
    int num_files = 0;
    int num_dirs = 0;
    file_info *files;
    int i;

    // Open the file
    fd = fopen(path, "r");
    if (!fd) {
        perror("fopen");
        return;
    }

    // Read the file line by line
    while (fgets(line, sizeof(line), fd)) {
        // Tokenize the line
        token = strtok(line, " ");
        tokens[0] = token;
        for (i = 1; i < 3; i++) {
            token = strtok(NULL, " ");
            tokens[i] = token;
        }

        // Check if the line is a file
        if (tokens[0] && tokens[1] && tokens[2]) {
            // Get the file size
            file_info file;
            file.size = atoll(tokens[1]);
            file.path = tokens[2];

            // Add the file to the list of files
            files = (file_info *)realloc(files, (num_files + 1) * sizeof(file_info));
            files[num_files] = file;
            num_files++;
            total_size += file.size;
        }
        // Check if the line is a directory
        else if (tokens[0] && tokens[1]) {
            num_dirs++;
        }
    }

    // Close the file
    fclose(fd);

    // Sort the files by size
    qsort(files, num_files, sizeof(file_info), compare_file_sizes);

    // Print the file information
    printf("Total size: %lld bytes\n", total_size);
    printf("Number of files: %d\n", num_files);
    printf("Number of directories: %d\n", num_dirs);
    printf("\nLargest files:\n");
    for (i = 0; i < num_files; i++) {
        print_file_info(&files[i]);
    }

    // Free the memory
    free(files);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Analyze the disk space
    analyze_disk_space(argv[1]);

    return EXIT_SUCCESS;
}