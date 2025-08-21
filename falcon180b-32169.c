//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[])
{
    int fd;
    char buffer[BUFFER_SIZE];
    int bytes_read;
    int bytes_written;
    char *output_file_name = "recovered.txt";

    if (argc!= 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        exit(1);
    }

    fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        printf("Error opening input file\n");
        exit(1);
    }

    fd_set input_fds;
    FD_ZERO(&input_fds);
    FD_SET(fd, &input_fds);

    int max_fd = fd;
    int bytes_recovered = 0;

    while (1) {
        int select_result = select(max_fd + 1, &input_fds, NULL, NULL, NULL);
        if (select_result == -1) {
            printf("Error in select()\n");
            exit(1);
        }

        if (FD_ISSET(fd, &input_fds)) {
            bytes_read = read(fd, buffer, BUFFER_SIZE);
            if (bytes_read == -1) {
                printf("Error reading from input file\n");
                exit(1);
            }

            if (bytes_read == 0) {
                printf("End of input file reached\n");
                break;
            }

            bytes_recovered += bytes_read;

            int output_fd = open(output_file_name, O_WRONLY | O_CREAT | O_APPEND);
            if (output_fd == -1) {
                printf("Error opening output file\n");
                exit(1);
            }

            bytes_written = write(output_fd, buffer, bytes_read);
            if (bytes_written!= bytes_read) {
                printf("Error writing to output file\n");
                exit(1);
            }

            close(output_fd);
        }
    }

    printf("Recovered %d bytes to %s\n", bytes_recovered, output_file_name);

    close(fd);
    return 0;
}