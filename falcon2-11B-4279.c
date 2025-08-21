//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

int main() {
    int server_fd, new_socket, listen_fd, portno;
    struct sockaddr_in server_addr, client_addr;
    struct sockaddr_in addr;
    int addrlen;
    char buffer[1024];
    char response[1024];

    portno = 8080; // Set your port number here

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_fd < 0) {
        fprintf(stderr, "Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(portno);

    if (bind(listen_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        fprintf(stderr, "Error on binding\n");
        exit(1);
    }

    if (listen(listen_fd, 3) < 0) {
        fprintf(stderr, "Error on listening\n");
        exit(1);
    }

    while (1) {
        new_socket = accept(listen_fd, (struct sockaddr*)&client_addr, &addrlen);

        if (new_socket < 0) {
            fprintf(stderr, "Error on accept\n");
            exit(1);
        }

        printf("Client connected\n");

        while (1) {
            bzero(buffer, 1024);

            if (read(new_socket, buffer, 1024) <= 0) {
                break;
            }

            printf("Received: %s\n", buffer);

            if (strstr(buffer, "GET /index.html HTTP/1.1\r\n")) {
                strcpy(response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Hello, World!</h1></body></html>");
            } else if (strstr(buffer, "GET /images/logo.png HTTP/1.1\r\n")) {
                strcpy(response, "HTTP/1.1 200 OK\r\nContent-Type: image/png\r\n\r\nR0lGODlhIAAAJANYSAP///wAAACH5BAEAAAAALAAAAAABAAEAAAICRAEAOw==");
            } else {
                strcpy(response, "HTTP/1.1 404 Not Found\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Not Found</h1></body></html>");
            }

            printf("Sending: %s\n", response);

            if (write(new_socket, response, strlen(response)) < 0) {
                fprintf(stderr, "Error on writing\n");
                exit(1);
            }

            printf("Sent\n");
        }

        printf("Client disconnected\n");
        close(new_socket);
    }

    return 0;
}