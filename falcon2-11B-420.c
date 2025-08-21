//Falcon2-11B DATASET v1.0 Category: Networking ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Function to create a TCP socket
int create_socket() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

// Function to connect to a remote host
int connect_to_remote(int sockfd, const char* hostname, const char* port) {
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(atoi(port));
    server_addr.sin_addr.s_addr = inet_addr(hostname);

    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }
    return 0;
}

// Function to send data to the remote host
int send_data(int sockfd, const char* data) {
    return send(sockfd, data, strlen(data), 0);
}

// Function to receive data from the remote host
int receive_data(int sockfd, char* buffer, int buffer_size) {
    return recv(sockfd, buffer, buffer_size, 0);
}

int main() {
    int sockfd = create_socket();
    if (sockfd == -1) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    char hostname[] = "example.com";
    char port[] = "12345";

    int connected = connect_to_remote(sockfd, hostname, port);
    if (connected == -1) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }

    char message[] = "Hello, World!";
    int message_length = strlen(message);

    send_data(sockfd, message);
    printf("Message sent: %s\n", message);

    char received_message[256];
    int received_message_length = receive_data(sockfd, received_message, sizeof(received_message));
    if (received_message_length == -1) {
        perror("data reception failed");
        exit(EXIT_FAILURE);
    }

    printf("Received message: %s\n", received_message);

    close(sockfd);
    return 0;
}