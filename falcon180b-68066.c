//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

// Function to send HTTP request to server
int send_request(int sockfd) {
    char request[BUFFER_SIZE];
    strcpy(request, "GET / HTTP/1.1\r\nHost: www.example.com\r\nConnection: close\r\n\r\n");
    int n = send(sockfd, request, strlen(request), 0);
    if (n < 0) {
        printf("Failed to send request\n");
        return -1;
    }
    printf("Request sent successfully\n");
    return 0;
}

// Function to receive HTTP response from server
int receive_response(int sockfd) {
    char response[BUFFER_SIZE];
    memset(response, 0, BUFFER_SIZE);
    int n = recv(sockfd, response, BUFFER_SIZE, 0);
    if (n < 0) {
        printf("Failed to receive response\n");
        return -1;
    }
    printf("Response received successfully\n");
    printf("HTTP response:\n%s", response);
    return 0;
}

// Function to create TCP socket
int create_socket() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Failed to create socket\n");
        return -1;
    }
    printf("Socket created successfully\n");
    return sockfd;
}

// Function to connect to server
int connect_to_server(int sockfd, char* server_ip, int port) {
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, server_ip, &server_addr.sin_addr);
    int n = connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr));
    if (n < 0) {
        printf("Failed to connect to server\n");
        return -1;
    }
    printf("Connected to server successfully\n");
    return 0;
}

// Main function to run the HTTP client
int main() {
    char server_ip[20] = "127.0.0.1";
    int port = 80;
    int sockfd = create_socket();
    if (sockfd < 0) {
        return sockfd;
    }
    connect_to_server(sockfd, server_ip, port);
    if (sockfd < 0) {
        return sockfd;
    }
    send_request(sockfd);
    receive_response(sockfd);
    close(sockfd);
    return 0;
}