//Falcon-180B DATASET v1.0 Category: Firewall ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <signal.h>
#include <sys/wait.h>

#define MAXLINE 1024
#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10

int main(int argc, char **argv) {
    int listen_socket, client_socket, max_socket, addrlen, new_socket, i;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAXLINE];

    // Create socket
    if ((listen_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket to address and port
    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(listen_socket, BACKLOG) < 0) {
        perror("listen failed");
        exit(1);
    }

    addrlen = sizeof(struct sockaddr_in);
    puts("Firewall is running...");

    while (TRUE) {
        // Accept a new connection
        if ((new_socket = accept(listen_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen)) < 0) {
            perror("accept failed");
            exit(1);
        }

        // Fork a new process to handle the connection
        if ((pid_t)new_socket == -1) {
            perror("fork");
            exit(1);
        } else if (new_socket > 0) {
            close(new_socket);
        }
    }

    return 0;
}