//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Listening for incoming connections...\n");

    while (1) {
        fd_set read_fds;
        FD_ZERO(&read_fds);
        FD_SET(sock, &read_fds);

        struct timespec ts = {
            .tv_sec = 1,
            .tv_nsec = 0
        };

        select(sock + 1, &read_fds, NULL, NULL, &ts);

        if (FD_ISSET(sock, &read_fds)) {
            socklen_t client_len = sizeof(server_addr);
            int client_sock = accept(sock, (struct sockaddr *)&server_addr, &client_len);

            if (client_sock < 0) {
                perror("accept failed");
                continue;
            }

            printf("New client connection from %s:%d\n",
                   inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));

            send(client_sock, "Hello, client!", 13, 0);

            while (1) {
                char buffer[1024];
                ssize_t ret = recv(client_sock, buffer, 1024, 0);

                if (ret < 0) {
                    perror("recv failed");
                    break;
                }

                printf("Client message: %s\n", buffer);

                send(client_sock, "Hello again, client!", 13, 0);
            }
        }
    }

    return 0;
}