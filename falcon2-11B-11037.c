//Falcon2-11B DATASET v1.0 Category: Intrusion detection system ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 1234
#define MAX_BUFFER_SIZE 1024
#define MIN_THRESHOLD 3
#define MAX_THRESHOLD 20

// Function to handle incoming connections
void handle_connection(int socket_fd, int client_socket_fd) {
    char buffer[MAX_BUFFER_SIZE];
    while (1) {
        int bytes_read = read(client_socket_fd, buffer, MAX_BUFFER_SIZE);
        if (bytes_read == 0) {
            printf("Client disconnected.\n");
            break;
        } else if (bytes_read == -1) {
            printf("Error reading from client.\n");
            break;
        } else {
            printf("Received: %s\n", buffer);
        }
    }
    close(client_socket_fd);
    close(socket_fd);
}

// Function to start listening for incoming connections
void start_listening() {
    int server_socket_fd, client_socket_fd;
    struct sockaddr_in server_address;
    struct sockaddr_in client_address;
    int yes = 1;
    if ((server_socket_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Error creating socket");
        exit(1);
    }
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);
    if (bind(server_socket_fd, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("Error binding socket");
        exit(1);
    }
    if (listen(server_socket_fd, 5) == -1) {
        perror("Error listening on socket");
        exit(1);
    }
    printf("Listening on port %d...\n", PORT);
    while (1) {
        if ((client_socket_fd = accept(server_socket_fd, (struct sockaddr *)&client_address, (socklen_t*)&yes)) == -1) {
            perror("Error accepting connection");
            exit(1);
        }
        handle_connection(server_socket_fd, client_socket_fd);
    }
    return;
}

int main() {
    start_listening();
    return 0;
}