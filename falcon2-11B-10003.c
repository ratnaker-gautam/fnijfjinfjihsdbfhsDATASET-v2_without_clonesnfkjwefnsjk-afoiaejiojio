//Falcon2-11B DATASET v1.0 Category: Networking ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define MAX_BUFFER_SIZE 1024
#define SERVER_PORT 8888

int main(int argc, char *argv[]) {
    // create a socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        fprintf(stderr, "Error: failed to create socket\n");
        exit(EXIT_FAILURE);
    }

    // bind the socket to a specific port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(SERVER_PORT);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        fprintf(stderr, "Error: failed to bind socket to port %d\n", SERVER_PORT);
        exit(EXIT_FAILURE);
    }

    // listen for incoming connections
    listen(server_fd, 5);

    while (1) {
        // accept a new connection
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd == -1) {
            fprintf(stderr, "Error: failed to accept new connection\n");
            exit(EXIT_FAILURE);
        }

        // read input from the client
        char buffer[MAX_BUFFER_SIZE];
        memset(buffer, 0, sizeof(buffer));
        int bytes_read = read(client_fd, buffer, sizeof(buffer));
        if (bytes_read <= 0) {
            fprintf(stderr, "Error: failed to read input from client\n");
            exit(EXIT_FAILURE);
        }

        // echo the input back to the client
        bytes_read = write(client_fd, buffer, bytes_read);
        if (bytes_read <= 0) {
            fprintf(stderr, "Error: failed to write output to client\n");
            exit(EXIT_FAILURE);
        }

        // close the connection
        close(client_fd);
    }

    return 0;
}