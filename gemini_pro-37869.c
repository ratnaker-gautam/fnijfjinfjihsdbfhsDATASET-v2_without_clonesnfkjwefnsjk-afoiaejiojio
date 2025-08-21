//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define PORT 8080

int main(int argc, char const *argv[]) {
    // Server initialization
    int server_fd, new_socket, valread;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[1024] = {0};
    const char *hello = "Hello from server";

    // Oh no! Socket creation failed! Let's freak out!
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    } else {
        printf("==> Server socket created successfully\n");
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Socket binding error? Gosh, this is a nightmare!
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    } else {
        printf("==> Socket bound successfully\n");
    }

    // Client listening error? Oh, the horror!
    if (listen(server_fd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    } else {
        printf("==> Server listening on port %d\n", PORT);
    }

    // Client connection error? We're doomed!
    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen)) < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    } else {
        printf("==> Client connected: %s:%d\n", inet_ntoa(address.sin_addr), ntohs(address.sin_port));
    }

    // Oops! We're having trouble reading from the client!
    valread = read(new_socket, buffer, 1024);
    if (valread < 0) {
        perror("read failed");
        exit(EXIT_FAILURE);
    } else {
        printf("==> Client message: %s\n", buffer);
    }

    // Oh my! Writing back to the client is a disaster!
    send(new_socket, hello, strlen(hello), 0);
    if (valread < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    } else {
        printf("==> Server message sent: %s\n", hello);
    }

    // Client disconnection error? Let's panic!
    if (close(new_socket) < 0) {
        perror("close failed");
        exit(EXIT_FAILURE);
    } else {
        printf("==> Client connection closed\n");
    }

    // Socket shutdown error? Oh, the agony!
    if (shutdown(server_fd, SHUT_RDWR) < 0) {
        perror("shutdown failed");
        exit(EXIT_FAILURE);
    } else {
        printf("==> Server socket shut down\n");
    }

    return 0;
}