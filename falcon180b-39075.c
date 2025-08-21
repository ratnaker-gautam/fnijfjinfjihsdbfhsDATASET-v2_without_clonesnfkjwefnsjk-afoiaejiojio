//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/time.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd, new_socket, valread, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];
    int addrlen = sizeof(cli_addr);

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_fd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, (char *)&valread,
              sizeof(int));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_fd, BACKLOG) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (TRUE) {
        printf("Waiting for connections...\n");
        conn_fd = accept(listen_fd, (struct sockaddr *)&cli_addr, &addrlen);

        if (conn_fd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("Connection Established with the Client\n");

        while (TRUE) {
            bzero(buffer, 1024);
            sd = read(conn_fd, buffer, 1024);

            if (sd <= 0) {
                if (sd == 0) {
                    printf("Client Disconnected\n");
                } else {
                    perror("read");
                }

                close(conn_fd);
                break;
            }

            buffer[sd] = '\0';
            printf("Received Message: %s\n", buffer);

            if (strcmp(buffer, "exit") == 0) {
                break;
            }
        }
    }

    close(listen_fd);
    return 0;
}