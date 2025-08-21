//MISTRAL-7B DATASET v1.0 Category: Digital Diary ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>

#define DIARY_FILE "diary.txt"
#define MAX_LENGTH 2048

int main() {
    int diary_file_fd = open(DIARY_FILE, O_RDWR | O_CREAT | O_EXCL, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

    if (diary_file_fd < 0) { // Paranoid check: file already exists?
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    umask(0);
    chmod(DIARY_FILE, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

    char input[MAX_LENGTH];
    time_t current_time;
    struct tm *local_time;

    while (1) {
        printf("Enter your diary entry (type 'exit' to quit):\n");
        fgets(input, MAX_LENGTH, stdin);

        if (strstr(input, "exit") != NULL) {
            break;
        }

        local_time = localtime(&current_time);
        strftime(input + strlen(input), MAX_LENGTH - strlen(input), "\n%Y-%m-%d %H:%M:%S", local_time);

        if (lseek(diary_file_fd, 0, SEEK_END) < 0) { // Paranoid check: failed to move file pointer to end?
            perror("Error moving file pointer to end");
            exit(EXIT_FAILURE);
        }

        if (write(diary_file_fd, input, strlen(input) + 1) < 0) { // Paranoid check: failed to write to file?
            perror("Error writing to file");
            exit(EXIT_FAILURE);
        }
    }

    close(diary_file_fd);

    printf("Diary saved successfully.\n");

    return EXIT_SUCCESS;
}