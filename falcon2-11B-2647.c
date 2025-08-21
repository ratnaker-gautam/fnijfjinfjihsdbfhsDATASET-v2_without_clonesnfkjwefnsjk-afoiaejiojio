//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    // Initialize the server socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }
    
    // Set up the socket address structure
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_address.sin_port = htons(8080);
    
    // Bind the socket to the address structure
    if (bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }
    
    // Listen for incoming connections
    listen(server_socket, 5);
    
    // Accept a connection
    int client_socket = accept(server_socket, NULL, NULL);
    if (client_socket < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }
    
    // Read data from the client
    char buffer[1024];
    int bytes_read = recv(client_socket, buffer, sizeof(buffer), 0);
    if (bytes_read < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("Received data: %s\n", buffer);
    
    // Send data back to the client
    char response[] = "Hello, client!";
    send(client_socket, response, sizeof(response), 0);
    
    // Close the socket
    close(client_socket);
    close(server_socket);
    
    return 0;
}