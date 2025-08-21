//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int client_socket, bytes_received;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in server_addr;

    // Create socket
    client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket == -1) {
        printf("Error: Failed to create socket.\n");
        return 1;
    }

    // Connect to server
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    if (connect(client_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error: Failed to connect to server.\n");
        close(client_socket);
        return 1;
    }

    // Send request to server
    send(client_socket, "GET /speed_test HTTP/1.1\r\nHost: 127.0.0.1:8080\r\nConnection: close\r\n\r\n", strlen("GET /speed_test HTTP/1.1\r\nHost: 127.0.0.1:8080\r\nConnection: close\r\n\r\n"), 0);

    // Receive response from server
    bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
    if (bytes_received <= 0) {
        printf("Error: Failed to receive response from server.\n");
        close(client_socket);
        return 1;
    }

    // Close socket
    close(client_socket);

    // Print response
    printf("Response:\n%s", buffer);

    return 0;
}