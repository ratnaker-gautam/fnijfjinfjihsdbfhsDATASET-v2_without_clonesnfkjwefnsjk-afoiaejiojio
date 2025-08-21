//Falcon-180B DATASET v1.0 Category: Network Ping Test ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX 100
#define PORT 12345

struct sockaddr_in server;

int main(int argc, char *argv[]) {
    int sockfd, n;
    char send_data[MAX], recv_data[MAX];
    int addrlen = sizeof(server);

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(0);
    }

    // Initialize server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    server.sin_port = htons(PORT);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server, addrlen) == -1) {
        printf("Error connecting to server\n");
        exit(0);
    }

    // Send data to server
    strcpy(send_data, "PING");
    if (send(sockfd, send_data, strlen(send_data), 0) == -1) {
        printf("Error sending data\n");
        exit(0);
    }

    // Receive data from server
    if (recv(sockfd, recv_data, MAX, 0) == -1) {
        printf("Error receiving data\n");
        exit(0);
    }

    // Print received data
    printf("Received data: %s\n", recv_data);

    // Close socket
    close(sockfd);
    return 0;
}