//MISTRAL-7B DATASET v1.0 Category: Simple Web Server ; Style: shape shifting
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

typedef struct {
    char shape;
    int color_r;
    int color_g;
    int color_b;} Shape;

Shape shapes[5] = {
    {'R', 255, 0, 0},
    {'G', 0, 255, 0},
    {'B', 0, 0, 255},
    {'S', 255, 255, 255},
    {'T', 128, 128, 128}};

void handle_request(int client_socket, char *request) {
    int i;
    for (i = 0; i < 5; i++) {
        if (strcmp(request, "/shape/") == 0 && strcmp(request + 7, shapes[i].shape) == 0) {
            send(client_socket, &shapes[i], sizeof(Shape), 0);
            return;
        }
    }
    send(client_socket, "404 Not Found\n\n", 15, 0);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d\n", PORT);

    while (true) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        read(new_socket, buffer, BUFFER_SIZE);
        handle_request(new_socket, buffer);
        close(new_socket);
    }

    return 0;
}