//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <time.h>
#include <signal.h>

#define MAX_MESSAGES 10

struct message {
    long mtype;
    char mtext[100];
};

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <fifo_name>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Create a FIFO
    if (mkfifo(argv[1], 0666) == -1) {
        perror("mkfifo");
        exit(EXIT_FAILURE);
    }

    // Open the FIFO for reading
    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    // Receive messages from the FIFO
    struct message msg;
    while (1) {
        if (read(fd, &msg, sizeof(msg)) == -1) {
            perror("read");
            exit(EXIT_FAILURE);
        }

        // Print the message
        printf("Received message: %s\n", msg.mtext);
    }

    // Close the FIFO
    close(fd);

    return EXIT_SUCCESS;
}