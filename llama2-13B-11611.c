//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file1> <file2> ...\n", argv[0]);
        return 1;
    }

    // Create an array to store the file names
    char *file_names[argc];
    for (int i = 0; i < argc; i++) {
        file_names[i] = argv[i];
    }

    // Create a structure to store the file information
    struct file_info {
        char *name;
        long size;
        int lines;
        int words;
    };

    // Create an array to store the file information
    struct file_info *file_infos;
    file_infos = calloc(argc, sizeof(struct file_info));

    // Loop through the files and retrieve their information
    for (int i = 0; i < argc; i++) {
        // Open the file and read its size
        FILE *file = fopen(file_names[i], "r");
        if (file == NULL) {
            perror("Error opening file");
            return 1;
        }
        long size = ftell(file);
        fseek(file, 0, SEEK_SET);

        // Count the number of lines and words
        char buffer[BUFFER_SIZE];
        int lines = 0;
        int words = 0;
        while (fgets(buffer, BUFFER_SIZE, file)) {
            lines++;
            words += strcspn(buffer, "\n");
        }

        // Store the file information in the array
        file_infos[i].name = file_names[i];
        file_infos[i].size = size;
        file_infos[i].lines = lines;
        file_infos[i].words = words;

        // Close the file
        fclose(file);
    }

    // Print the file information
    for (int i = 0; i < argc; i++) {
        printf("%-20s %ld %d %d\n", file_infos[i].name, file_infos[i].size, file_infos[i].lines, file_infos[i].words);
    }

    // Free the memory
    free(file_infos);

    return 0;
}