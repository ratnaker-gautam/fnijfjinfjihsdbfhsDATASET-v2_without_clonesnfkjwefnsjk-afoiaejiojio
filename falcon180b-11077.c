//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX 1024
#define PORT 8080
#define SA struct sockaddr

void die(const char *s) {
    perror(s);
    exit(1);
}

int main(int argc, char **argv) {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    char buffer[MAX];
    int opt = 1;

    // Create socket
    if ((listen_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0)
        die("socket failed");

    // Set options on the socket
    if (setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)))
        die("setsockopt");

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to an address and port
    if (bind(listen_socket, (SA *)&server_addr, sizeof(server_addr)) < 0)
        die("bind failed");

    // Listen for incoming connections
    if (listen(listen_socket, 5) < 0)
        die("listen");

    while (1) {
        // Accept a new connection
        addr_size = sizeof(client_addr);
        if ((client_socket = accept(listen_socket, (SA *)&client_addr, &addr_size)) < 0)
            die("accept");

        printf("New connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Send welcome message to client
        send(client_socket, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);

        // Receive data from client
        memset(buffer, 0, MAX);
        if (recv(client_socket, buffer, MAX, 0) <= 0) {
            printf("Client disconnected\n");
            close(client_socket);
            continue;
        }

        printf("Received message: %s\n", buffer);

        // Send response back to client
        send(client_socket, "Thank you for connecting!\n", strlen("Thank you for connecting!\n"), 0);

        // Close client socket
        close(client_socket);
    }

    return 0;
}