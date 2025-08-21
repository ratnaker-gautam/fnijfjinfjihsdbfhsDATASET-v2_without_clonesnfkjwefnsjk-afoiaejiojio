//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define MAX_CLIENTS 10
#define PATH "/tmp/myfifo"

int main() {
    int fifo = open(PATH, O_RDWR);
    if (fifo == -1) {
        printf("Error opening FIFO\n");
        exit(1);
    }

    int client_fd[MAX_CLIENTS];
    int num_clients = 0;

    while (1) {
        fd_set master_fds;
        FD_ZERO(&master_fds);
        FD_SET(fifo, &master_fds);

        for (int i = 0; i < num_clients; i++) {
            FD_SET(client_fd[i], &master_fds);
        }

        int max_fd = fifo;
        for (int i = 0; i < num_clients; i++) {
            if (client_fd[i] > max_fd) {
                max_fd = client_fd[i];
            }
        }

        int result = select(max_fd + 1, &master_fds, NULL, NULL, NULL);

        if (result == -1) {
            printf("Error with select\n");
            exit(1);
        }

        if (FD_ISSET(fifo, &master_fds)) {
            char buffer[BUFFER_SIZE];
            int bytes_read = read(fifo, buffer, BUFFER_SIZE);

            if (bytes_read == 0) {
                printf("Client disconnected\n");
                close(client_fd[--num_clients]);
            } else {
                for (int i = 0; i < num_clients; i++) {
                    write(client_fd[i], buffer, bytes_read);
                }
            }
        }

        for (int i = 0; i < num_clients; i++) {
            if (FD_ISSET(client_fd[i], &master_fds)) {
                char buffer[BUFFER_SIZE];
                int bytes_read = read(client_fd[i], buffer, BUFFER_SIZE);

                if (bytes_read == 0) {
                    printf("Client disconnected\n");
                    close(client_fd[i]);
                    client_fd[i] = 0;
                } else {
                    write(fifo, buffer, bytes_read);
                }
            }
        }
    }

    return 0;
}