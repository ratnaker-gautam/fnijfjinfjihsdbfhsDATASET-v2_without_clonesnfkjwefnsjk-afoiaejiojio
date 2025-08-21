//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_FILES 10
#define BUFFER_SIZE 1024

// Function to count words in a file
int count_words(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        return -1;
    }

    char buffer[BUFFER_SIZE];
    int word_count = 0;
    while (fgets(buffer, BUFFER_SIZE, file) != NULL) {
        char *token = strtok(buffer, " \n\t");
        while (token != NULL) {
            word_count++;
            token = strtok(NULL, " \n\t");
        }
    }

    fclose(file);
    return word_count;
}

// Master function to coordinate activities
void master_process(char *files[], int num_files) {
    int pipefd[2];
    pipe(pipefd);
    int total_words = 0;

    for (int i = 0; i < num_files; i++) {
        pid_t pid = fork();
        if (pid < 0) {
            perror("Fork failed");
            exit(EXIT_FAILURE);
        }
        else if (pid == 0) { // Child process
            close(pipefd[0]); // Close unused read end
            int count = count_words(files[i]);
            write(pipefd[1], &count, sizeof(count));
            close(pipefd[1]); // Close write end and exit
            exit(0);
        }
    }

    // Parent process closes the write end and waits for children
    close(pipefd[1]);
    
    for (int i = 0; i < num_files; i++) {
        int count;
        read(pipefd[0], &count, sizeof(count));
        total_words += count;
    }
    
    close(pipefd[0]); // Close read end

    // Wait for all child processes to complete
    for (int i = 0; i < num_files; i++) {
        wait(NULL);
    }

    printf("Total word count across files: %d\n", total_words);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file1> <file2> ...\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char *files[MAX_FILES];
    int num_files = argc - 1;

    // Ensure we do not exceed the maximum number of files
    if (num_files > MAX_FILES) {
        fprintf(stderr, "Error: Maximum of %d files allowed\n", MAX_FILES);
        exit(EXIT_FAILURE);
    }

    // Store file names from command line arguments
    for (int i = 0; i < num_files; i++) {
        files[i] = argv[i + 1];
    }

    // Start the master process
    master_process(files, num_files);

    return 0;
}