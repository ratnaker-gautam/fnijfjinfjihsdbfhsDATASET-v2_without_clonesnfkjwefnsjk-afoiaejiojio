//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_SOCKETS 10
#define MAX_DATA_SIZE 1024

struct socket {
    int sockfd;
    char remote_ip[20];
    int remote_port;
    bool is_active;
};

int main() {
    struct socket sockets[MAX_SOCKETS] = {0};
    int num_sockets = 0;
    int max_socket_fd = 0;
    fd_set master_fds, read_fds;

    FD_ZERO(&master_fds);

    while (1) {
        FD_ZERO(&read_fds);

        for (int i = 0; i < num_sockets; i++) {
            FD_SET(sockets[i].sockfd, &read_fds);
            if (sockets[i].sockfd > max_socket_fd) {
                max_socket_fd = sockets[i].sockfd;
            }
        }

        select(max_socket_fd + 1, &read_fds, NULL, NULL, NULL);

        for (int i = 0; i < num_sockets; i++) {
            if (FD_ISSET(sockets[i].sockfd, &read_fds)) {
                char buffer[MAX_DATA_SIZE];
                int bytes_received = recv(sockets[i].sockfd, buffer, MAX_DATA_SIZE, 0);

                if (bytes_received <= 0) {
                    close(sockets[i].sockfd);
                    sockets[i] = (struct socket) {0};
                    num_sockets--;
                    FD_CLR(sockets[i].sockfd, &master_fds);
                } else {
                    // Process received data
                    printf("Received data from %s:%d\n", sockets[i].remote_ip, sockets[i].remote_port);
                }
            }
        }
    }

    return 0;
}