//Falcon-180B DATASET v1.0 Category: Networking ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

// Function to print error message and exit
void error(char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int client_socket, new_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    socklen_t addr_size;
    int opt = 1;

    // Create socket
    if ((client_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0)
        error("socket failed");

    // Set options on the socket
    if (setsockopt(client_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)))
        error("setsockopt");

    // Connect to server
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(SERVER_PORT);

    if (connect(client_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        error("connect failed");

    // Receive messages from server and display them
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        addr_size = sizeof(client_addr);
        if (recv(client_socket, buffer, BUFFER_SIZE, 0) < 0)
            error("recv");
        printf("Server: %s\n", buffer);
    }

    // Close socket
    close(client_socket);
    return 0;
}