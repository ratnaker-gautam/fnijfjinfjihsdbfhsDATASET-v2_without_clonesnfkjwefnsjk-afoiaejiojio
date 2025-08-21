//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 256

void capulet_family(int new_socket) {
    char buffer[BUFFER_SIZE] = {0};
    while (1) {
        read(new_socket, buffer, sizeof(buffer));
        printf("Capulet: I received your token of love: %s\n", buffer);
        
        if (strcmp(buffer, "Goodbye, my love!") == 0) {
            printf("Capulet: Farewell, dear Montague!\n");
            break;
        }
        
        char *response = "Capulet acknowledges your love.";
        send(new_socket, response, strlen(response), 0);
        memset(buffer, 0, sizeof(buffer));
    }
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Creating socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    // Defining the address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listening
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Capulet's abode is waiting for Montague...\n");
    
    // Accepting the client
    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    capulet_family(new_socket);

    // Closing the socket
    close(new_socket);
    close(server_fd);

    return 0;
}