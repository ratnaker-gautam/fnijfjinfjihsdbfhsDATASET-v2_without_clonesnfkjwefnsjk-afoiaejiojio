//MISTRAL-7B DATASET v1.0 Category: Simple Web Server ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define PORT 8080

void send_file(int client_fd, char *file_path) {
    int file_fd = open(file_path, O_RDONLY);
    if (file_fd == -1) {
        perror("Error opening file");
        return;
    }

    ssize_t read_bytes;
    char buffer[1024];

    while ((read_bytes = read(file_fd, buffer, sizeof(buffer))) > 0) {
        write(client_fd, buffer, read_bytes);
    }

    close(file_fd);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Surprise! Let's create a socket first!
    printf("Creating socket...\n");
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Surprise! Let's configure the address and port!
    printf("Configuring address and port...\n");
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Surprise! Let's bind the socket!
    printf("Binding socket to address and port...\n");
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Surprise! Let's listen for incoming connections!
    printf("Listening for incoming connections...\n");
    if (listen(server_fd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Surprise! Let's accept a new connection!
    printf("Accepting new connection...\n");
    if ((new_socket = accept(server_fd, (struct sockaddr *)&address,
                                 (socklen_t*)&addrlen)) < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    // Surprise! Let's send a welcome message!
    printf("Sending welcome message...\n");
    send(new_socket, "Welcome to the Surprised Simple Web Server!\n", 48, 0);

    // Surprise! Let's handle the request and send the appropriate file!
    char request[1024];
    recv(new_socket, request, sizeof(request), 0);

    char *file_path = strstr(request, "/");

    if (file_path != NULL) {
        file_path += 1;
        send_file(new_socket, file_path);
    }

    // Surprise! Let's close the connection and socket!
    printf("Closing connection and socket...\n");
    close(new_socket);
    close(server_fd);

    printf("Server stopped.\n");
    return 0;
}