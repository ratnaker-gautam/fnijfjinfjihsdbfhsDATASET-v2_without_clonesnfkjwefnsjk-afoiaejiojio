//MISTRAL-7B DATASET v1.0 Category: Internet Speed Test Application ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

#define FILE_SIZE 1024 * 1024 // 1 MB
#define BUFFER_SIZE 4096

void print_ascii_art() {
    printf("\n----------------------------------\n");
    printf("|           Speed Test            |\n");
    printf("|----------------------------------|\n");
    printf("|               |               |\n");
    printf("|       <--- Downloading -->       |\n");
    printf("|               |               |\n");
    printf("----------------------------------\n");
}

double calculate_speed(int file_fd, int buffer_size) {
    struct stat file_stat;
    fstat(file_fd, &file_stat);
    long long total_bytes = file_stat.st_size;
    double start_time = clock();
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while ((bytes_read = read(file_fd, buffer, buffer_size)) > 0) {
        // Empty loop
    }

    double end_time = clock();
    double elapsed_time = (end_time - start_time) / CLOCKS_PER_SEC;

    double speed = (total_bytes / elapsed_time) / (1024.0 * 1024.0); // MB/s

    return speed;
}

int main(int argc, char **argv) {
    print_ascii_art();

    int file_fd = open("test.bin", O_RDONLY);

    if (file_fd < 0) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    double speed = calculate_speed(file_fd, BUFFER_SIZE);

    close(file_fd);

    printf("\nYour Internet Speed is: %.2f MB/s\n", speed);

    return EXIT_SUCCESS;
}