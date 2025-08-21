//Falcon-180B DATASET v1.0 Category: Chat server ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define BUFFERSIZE 1024

struct client_data {
    int socket;
    char username[20];
};

int main(int argc, char *argv[]) {
    int server_socket, new_socket, addrlen, valread, sd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFERSIZE];
    struct hostent *host;

    if (argc!= 2) {
        printf("Usage:./server <IP address>\n");
        exit(1);
    }

    printf("Server started on IP address %s\n", argv[1]);

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(server_socket, BACKLOG) < 0) {
        perror("listen");
        exit(1);
    }

    while (TRUE) {
        addrlen = sizeof(client_addr);
        if ((new_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addrlen)) < 0) {
            perror("accept");
            exit(1);
        }

        printf("New client connected with IP address %s and port %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        if ((sd = fork()) == 0) {
            close(server_socket);
            dup2(new_socket, 0);
            dup2(new_socket, 1);
            execlp("./client", "./client", argv[1], NULL);
            exit(1);
        } else {
            close(new_socket);
        }
    }

    return 0;
}