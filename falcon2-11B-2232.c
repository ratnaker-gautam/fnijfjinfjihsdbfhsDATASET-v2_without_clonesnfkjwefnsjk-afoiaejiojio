//Falcon2-11B DATASET v1.0 Category: Smart home automation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int server_fd, client_fd, port_number;
    struct sockaddr_in server_address, client_address;
    socklen_t address_size;

    // Set up the socket and bind it to a port number
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket failed");
        return 1;
    }

    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(5000);

    if (bind(server_fd, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("bind failed");
        return 1;
    }

    listen(server_fd, 3);

    // Accept the connection from the client
    client_fd = accept(server_fd, (struct sockaddr *)&client_address, &address_size);
    if (client_fd == -1) {
        perror("accept failed");
        return 1;
    }

    // Receive data from the client
    char buffer[1024];
    int num_bytes = recv(client_fd, buffer, sizeof(buffer), 0);
    if (num_bytes < 0) {
        perror("recv failed");
        return 1;
    }

    printf("Received data from client: %s\n", buffer);

    // Send data back to the client
    send(client_fd, buffer, num_bytes, 0);

    // Close the socket
    close(client_fd);
    close(server_fd);

    return 0;
}