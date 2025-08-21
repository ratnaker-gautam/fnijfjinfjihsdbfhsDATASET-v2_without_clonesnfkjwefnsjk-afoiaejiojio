//Falcon2-11B DATASET v1.0 Category: Networking ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Function to send data to server
void send_data(int sockfd, char* data) {
    int num_bytes_sent = send(sockfd, data, strlen(data), 0);
    if (num_bytes_sent == -1) {
        perror("send");
        exit(1);
    }
}

// Function to receive data from server
char* receive_data(int sockfd) {
    char buffer[1024];
    int num_bytes_read = recv(sockfd, buffer, 1024, 0);
    if (num_bytes_read == -1) {
        perror("recv");
        exit(1);
    }
    return buffer;
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <server_ip>\n", argv[0]);
        exit(1);
    }

    // Create socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Create address struct for server
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080);
    server_address.sin_addr.s_addr = inet_addr(argv[1]);

    // Connect to server
    int connect_result = connect(sockfd, (struct sockaddr*)&server_address, sizeof(server_address));
    if (connect_result == -1) {
        perror("connect");
        exit(1);
    }

    // Send data to server
    char* data = "Hello, server!";
    send_data(sockfd, data);

    // Receive data from server
    char* response = receive_data(sockfd);
    printf("Server response: %s\n", response);

    // Close socket
    close(sockfd);

    return 0;
}