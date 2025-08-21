//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080
#define MAXLINE 1024
#define BUFLEN 128

void handle_client(int client_socket) {
    char buffer[MAXLINE];
    char request[MAXLINE];
    char response[MAXLINE];
    char hostname[MAXLINE];

    while (1) {
        printf("Enter Request: ");
        fgets(request, MAXLINE, stdin);
        printf("Response: %s\n", response);
        if (strcmp(request, "quit") == 0) {
            break;
        }
        gethostname(hostname, MAXLINE);
        printf("Request from: %s\n", hostname);
        strcpy(buffer, "HTTP/1.1 200 OK\r\n\r\n");
        strcpy(response, "<h1>Hello, World!</h1>\n");
        strcat(buffer, response);
        strcat(buffer, "\r\n");
        send(client_socket, buffer, strlen(buffer), 0);
    }

    close(client_socket);
    printf("Client disconnected\n");
}

int main(int argc, char *argv[]) {
    int server_socket, client_socket;
    struct sockaddr_in server_address;
    struct sockaddr_in client_address;
    int yes = 1;
    int option = 1;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket");
        exit(1);
    }

    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = htonl(INADDR_ANY);
    server_address.sin_port = htons(PORT);
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(server_socket, 3) < 0) {
        perror("listen");
        exit(1);
    }

    while (1) {
        printf("Waiting for connection...\n");
        client_socket = accept(server_socket, (struct sockaddr *)&client_address, (socklen_t*)&option);
        if (client_socket < 0) {
            perror("accept");
            exit(1);
        }

        handle_client(client_socket);
    }

    return 0;
}