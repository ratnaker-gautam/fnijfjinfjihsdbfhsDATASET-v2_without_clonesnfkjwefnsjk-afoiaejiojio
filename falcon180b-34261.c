//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"
#define BUFFER_SIZE 1024

// Function to handle errors
void error_handling(const char* message) {
    perror(message);
    exit(1);
}

int main() {
    // Create socket
    int client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket == -1) {
        error_handling("socket failed");
    }

    // Set up server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    // Connect to server
    if (connect(client_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        error_handling("connect failed");
    }

    // Send data to server
    char send_buffer[BUFFER_SIZE];
    strcpy(send_buffer, "Hello, World!");
    send(client_socket, send_buffer, strlen(send_buffer), 0);

    // Receive data from server
    char recv_buffer[BUFFER_SIZE];
    memset(recv_buffer, 0, BUFFER_SIZE);
    int bytes_received = recv(client_socket, recv_buffer, BUFFER_SIZE, 0);
    if (bytes_received == -1) {
        error_handling("recv failed");
    }

    // Print received data
    printf("Received: %s\n", recv_buffer);

    // Close socket
    close(client_socket);

    return 0;
}