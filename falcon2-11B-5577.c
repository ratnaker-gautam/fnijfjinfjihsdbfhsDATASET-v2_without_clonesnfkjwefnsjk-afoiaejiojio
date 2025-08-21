//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: retro

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <signal.h>
#include <errno.h>

#define MAX_CONNECTIONS 10

int main(int argc, char *argv[])
{
    // Initialize server socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("Socket creation failed");
        return 1;
    }

    // Set socket options
    int yes = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(int));

    // Bind server socket to port 8080
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(8080);

    if (bind(server_fd, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("Bind failed");
        return 1;
    }

    // Listen for incoming connections
    listen(server_fd, MAX_CONNECTIONS);

    while (1) {
        int client_fd = accept(server_fd, NULL, NULL);
        if (client_fd == -1) {
            perror("Accept failed");
            continue;
        }

        char buffer[1024];
        int n = read(client_fd, buffer, sizeof(buffer));
        if (n <= 0) {
            close(client_fd);
            continue;
        }

        buffer[n] = '\0';
        printf("Received message: %s\n", buffer);
        send(client_fd, "ACK\n", sizeof("ACK\n"), 0);

        close(client_fd);
    }

    close(server_fd);
    return 0;
}