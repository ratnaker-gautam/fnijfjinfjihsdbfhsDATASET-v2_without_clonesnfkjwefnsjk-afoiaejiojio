//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

// Constants
#define SERVER_IP "example.com"
#define SERVER_PORT 80
#define BUFFER_SIZE 4096
#define REQUEST "GET / HTTP/1.1\r\nHost: example.com\r\nConnection: close\r\n\r\n"

// Function declarations
int create_socket(const char *ip, int port);
void send_request(int sockfd);
int receive_response(int sockfd);
void close_socket(int sockfd);

int main() {
    // Create a socket
    int sockfd = create_socket(SERVER_IP, SERVER_PORT);
    if (sockfd < 0) {
        printf("Error creating socket.\n");
        return 1;
    }

    // Send HTTP request
    send_request(sockfd);

    // Receive HTTP response
    int response_length = receive_response(sockfd);
    if (response_length < 0) {
        printf("Error receiving response.\n");
        return 1;
    }

    // Close the socket
    close_socket(sockfd);

    // Calculate download speed
    time_t start_time, end_time;
    time(&start_time);
    while (response_length > 0) {
        time(&end_time);
        double elapsed_time = difftime(end_time, start_time);
        if (elapsed_time >= 1) {
            printf("Download speed: %f MB/s\n", (double)response_length / elapsed_time / 1024 / 1024);
            break;
        }
    }

    return 0;
}

int create_socket(const char *ip, int port) {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        return -1;
    }

    // Connect to the server
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(ip);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        return -1;
    }

    return sockfd;
}

void send_request(int sockfd) {
    // Send HTTP request
    int len = strlen(REQUEST);
    if (send(sockfd, REQUEST, len, 0) < len) {
        printf("Error sending request.\n");
    }
}

int receive_response(int sockfd) {
    // Receive HTTP response
    char buffer[BUFFER_SIZE];
    int response_length = 0;
    while (1) {
        int recv_len = recv(sockfd, buffer, BUFFER_SIZE, 0);
        if (recv_len <= 0) {
            break;
        }
        response_length += recv_len;
    }

    return response_length;
}

void close_socket(int sockfd) {
    // Close the socket
    close(sockfd);
}