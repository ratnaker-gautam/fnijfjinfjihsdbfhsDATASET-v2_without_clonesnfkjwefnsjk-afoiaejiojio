//Falcon2-11B DATASET v1.0 Category: Email Client ; Style: decentralized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <pthread.h>
#include <stdbool.h>
#include <time.h>

int main(int argc, char *argv[]) {
    // create socket
    int server_socket_fd;
    if ((server_socket_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Error creating socket");
        exit(1);
    }

    // initialize socket
    struct sockaddr_in server_address;
    bzero((char*) &server_address, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // bind socket
    if (bind(server_socket_fd, (struct sockaddr*) &server_address, sizeof(server_address)) == -1) {
        perror("Error binding socket");
        exit(1);
    }

    // listen for connections
    if (listen(server_socket_fd, 3) == -1) {
        perror("Error listening on socket");
        exit(1);
    }

    // accept incoming connections
    struct sockaddr_in client_address;
    socklen_t client_address_len = sizeof(client_address);
    int client_socket_fd;
    if ((client_socket_fd = accept(server_socket_fd, (struct sockaddr*) &client_address, &client_address_len)) == -1) {
        perror("Error accepting connection");
        exit(1);
    }

    // read data from client
    char buffer[1024];
    if (read(client_socket_fd, buffer, sizeof(buffer)) > 0) {
        printf("Received: %s\n", buffer);
    }

    // send data back to client
    printf("Hello, world! from server\n");
    write(client_socket_fd, "Hello, world! from server\n", strlen("Hello, world! from server\n"));

    // close socket
    close(client_socket_fd);
    close(server_socket_fd);

    return 0;
}