//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: secure
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
#include <utime.h>

#define MAX_FILE_SIZE (1024 * 1024 * 10) // 10 MB
#define MAX_WORD_COUNT (1024 * 1024 * 100) // 100 MB

int main(int argc, char *argv[]) {
    // Check if the user provided any arguments
    if (argc < 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    // Open the file in read-only mode
    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("Error opening file");
        return 2;
    }

    // Get the file size
    struct stat file_stat;
    fstat(fd, &file_stat);
    long file_size = file_stat.st_size;

    // Check if the file size is within the allowed range
    if (file_size > MAX_FILE_SIZE) {
        printf("Error: File size exceeds maximum allowed size (%ld bytes)\n", file_size);
        close(fd);
        return 3;
    }

    // Allocate memory for the word count array
    char *word_counts = calloc(MAX_WORD_COUNT, sizeof(char));
    if (word_counts == NULL) {
        perror("Error allocating memory for word counts");
        close(fd);
        return 4;
    }

    // Read the file into the word count array
    size_t bytes_read = 0;
    char buffer[4096];
    while ((bytes_read = read(fd, buffer, sizeof(buffer))) > 0) {
        for (size_t i = 0; i < bytes_read; i++) {
            char current_char = buffer[i];
            if (current_char == ' ' || current_char == '\n' || current_char == '\t') {
                // Increment the word count for the current word
                word_counts[current_char - ' ']++;
            }
        }
    }

    // Print the word count for each word in the file
    for (size_t i = 0; i < MAX_WORD_COUNT; i++) {
        if (word_counts[i] > 0) {
            printf("%c: %ld\n", (char)i, word_counts[i]);
        }
    }

    // Free memory allocated for the word count array
    free(word_counts);

    // Close the file
    close(fd);

    return 0;
}