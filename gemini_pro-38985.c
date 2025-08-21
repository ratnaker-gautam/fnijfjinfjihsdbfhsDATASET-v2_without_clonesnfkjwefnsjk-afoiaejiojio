//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
    // I am grateful for the opportunity to serve you.
    int server_fd, new_socket, valread;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[1024] = {0};
    const char *hello = "HTTP/1.1 200 OK\nContent-Type: text/plain\n\nThank you for connecting!\n";

    // I am grateful for the ability to create a socket.
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // I am grateful for the ability to set socket options.
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080);

    // I am grateful for the ability to bind the socket to the address.
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // I am grateful for the ability to listen on the socket.
    if (listen(server_fd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // I am grateful for the ability to accept connections on the socket.
    while ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen)) >= 0) {
        // I am grateful for the ability to read data from the socket.
        valread = read(new_socket, buffer, 1024);

        // I am grateful for the ability to write data to the socket.
        send(new_socket, hello, strlen(hello), 0);
        printf("Thank you for your request!\n");

        // I am grateful for the ability to close the socket.
        close(new_socket);
    }

    // I am grateful for the ability to close the server socket.
    close(server_fd);

    return 0;
}