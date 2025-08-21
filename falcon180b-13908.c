//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define MAX_DATA_SIZE 1024
#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"

int main(int argc, char *argv[]) {
    int client_socket;
    struct sockaddr_in server_addr;
    int opt = 1;
    char buffer[MAX_DATA_SIZE];
    int bytes_received;
    time_t start_time, end_time;
    double elapsed_time;

    // Create socket
    client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    printf("Socket created\n");

    // Set socket options
    if (setsockopt(client_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        printf("Error setting socket options\n");
        exit(1);
    }

    printf("Socket options set\n");

    // Connect to server
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    if (connect(client_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    // Send data
    strcpy(buffer, "Hello, World!");
    bytes_received = send(client_socket, buffer, strlen(buffer), 0);
    if (bytes_received == -1) {
        printf("Error sending data\n");
        exit(1);
    }

    printf("Data sent\n");

    // Receive data
    bytes_received = recv(client_socket, buffer, MAX_DATA_SIZE, 0);
    if (bytes_received == -1) {
        printf("Error receiving data\n");
        exit(1);
    }

    printf("Data received: %s\n", buffer);

    // Close socket
    close(client_socket);

    printf("Socket closed\n");

    return 0;
}