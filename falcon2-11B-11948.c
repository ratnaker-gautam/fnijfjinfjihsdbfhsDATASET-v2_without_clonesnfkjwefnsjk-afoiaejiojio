//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Function to establish a connection to an FTP server
int connect_to_server(const char* hostname, int port) {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);

    // Set up address information for connecting to the server
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(hostname);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return -1;
    }

    return sockfd;
}

// Function to send a command to the FTP server
int send_command(int sockfd, char* command) {
    // Send the command
    if (send(sockfd, command, strlen(command), 0) < 0) {
        perror("send");
        return -1;
    }

    return 0;
}

// Function to receive the response from the FTP server
int receive_response(int sockfd, char* response, int max_length) {
    // Receive the response
    int bytes_received = recv(sockfd, response, max_length, 0);
    if (bytes_received < 0) {
        perror("recv");
        return -1;
    }

    return 0;
}

// Function to close the connection to the FTP server
void close_connection(int sockfd) {
    close(sockfd);
}

int main() {
    char command[100];

    // Connect to the FTP server
    int sockfd = connect_to_server("ftp.example.com", 21);
    if (sockfd < 0) {
        perror("Failed to connect to FTP server");
        return 1;
    }

    // Send a command to the server
    printf("Enter command: ");
    fgets(command, sizeof(command), stdin);

    // Remove newline character from command
    command[strcspn(command, "\n")] = '\0';

    if (send_command(sockfd, command) < 0) {
        perror("Failed to send command");
        return 1;
    }

    // Receive the response from the server
    char response[100];
    if (receive_response(sockfd, response, sizeof(response)) < 0) {
        perror("Failed to receive response");
        return 1;
    }

    // Print the response
    printf("FTP Server: %s\n", response);

    // Close the connection
    close_connection(sockfd);

    return 0;
}