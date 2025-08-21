//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <netdb.h>

#define MAX_DATA_SIZE 1024
#define PORT_NUMBER 8080
#define SERVER_ADDRESS "127.0.0.1"

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    int opt = 1;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Socket creation failed\n");
        exit(0);
    }

    // Set options on the socket
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    // Connect to server
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(SERVER_ADDRESS);
    server_addr.sin_port = htons(PORT_NUMBER);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Connection failed\n");
        exit(0);
    }

    char send_data[MAX_DATA_SIZE];
    char recv_data[MAX_DATA_SIZE];

    // Send data to server
    strcpy(send_data, "Hello, World!");
    send(sockfd, send_data, strlen(send_data), 0);

    // Receive data from server
    memset(recv_data, 0, sizeof(recv_data));
    int bytes_received = recv(sockfd, recv_data, sizeof(recv_data), 0);
    if (bytes_received == -1) {
        printf("Data reception failed\n");
        exit(0);
    }

    // Print received data
    printf("Received data: %s\n", recv_data);

    // Close socket
    close(sockfd);
    return 0;
}