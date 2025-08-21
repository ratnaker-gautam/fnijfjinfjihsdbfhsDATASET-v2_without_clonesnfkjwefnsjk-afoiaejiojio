//Falcon-180B DATASET v1.0 Category: Firewall ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>

#define BUFFER_SIZE 1024
#define TRUE 1
#define FALSE 0

int main(int argc, char *argv[]) {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = TRUE;
    int addrlen = sizeof(client_addr);
    char buffer[BUFFER_SIZE];
    pid_t child_pid;

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_socket == -1) {
        perror("socket failed");
        exit(1);
    }

    setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(12345);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(listen_socket, 5) < 0) {
        perror("listen");
        exit(1);
    }

    while (TRUE) {
        printf("Waiting for a connection...\n");
        if ((client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            exit(1);
        }

        printf("Connection accepted.\n");
        child_pid = fork();

        if (child_pid < 0) {
            perror("fork");
            exit(1);
        } else if (child_pid == 0) {
            close(listen_socket);

            while (TRUE) {
                bzero(buffer, BUFFER_SIZE);
                if (recv(client_socket, buffer, BUFFER_SIZE, 0) <= 0) {
                    printf("Disconnected\n");
                    close(client_socket);
                    exit(0);
                }

                printf("Received message: %s", buffer);
            }
        } else {
            close(client_socket);
        }
    }

    return 0;
}