//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: creative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main() {
    int server_socket, new_socket, portno, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[256];
    char *p;

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    if (bind(server_socket, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        if ((new_socket = accept(server_socket, (struct sockaddr *) &cli_addr, (socklen_t *) &n)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("Got a connection from %s\n", inet_ntoa(cli_addr.sin_addr));
        if (fork() == 0) {
            // child process
            close(server_socket);
            while (1) {
                n = recv(new_socket, buffer, 256, 0);
                if (n < 0) {
                    perror("recv");
                    exit(EXIT_FAILURE);
                }
                if (n == 0) {
                    close(new_socket);
                    exit(EXIT_SUCCESS);
                }
                printf("Received %s\n", buffer);
                p = strtok(buffer, " ");
                while (p!= NULL) {
                    if (strcmp(p, "exit") == 0) {
                        printf("Shutting down...\n");
                        close(new_socket);
                        exit(EXIT_SUCCESS);
                    }
                    p = strtok(NULL, " ");
                }
            }
        }
    }
    return 0;
}