//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>

// Function to send HTTP request to the server
void send_request(int sockfd, char* url) {
    char request[1024] = {0};
    sprintf(request, "GET %s HTTP/1.1\r\nHost: example.com\r\n\r\n", url);

    send(sockfd, request, strlen(request), 0);
}

// Function to receive HTTP response from the server
void receive_response(int sockfd, char* url) {
    char response[1024] = {0};
    int len = read(sockfd, response, sizeof(response));

    if (len > 0) {
        printf("Response from %s:\n%s\n", url, response);
    } else {
        printf("Error: Failed to receive response\n");
    }
}

// Function to handle HTTP requests and responses
void handle_request(int sockfd, char* url) {
    send_request(sockfd, url);
    receive_response(sockfd, url);
}

// Function to create and bind the socket
int create_socket(char* server_ip, int server_port) {
    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(server_port);
    server_addr.sin_addr.s_addr = inet_addr(server_ip);

    if (bind(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    return sockfd;
}

// Function to listen for incoming connections
void listen_for_connections(int sockfd) {
    struct sockaddr_in client_addr;
    int client_addr_len = sizeof(client_addr);

    for (;;) {
        int client_fd = accept(sockfd, (struct sockaddr*)&client_addr, &client_addr_len);
        if (client_fd < 0) {
            perror("Error accepting connection");
            exit(1);
        }

        char url[1024] = {0};
        read(client_fd, url, sizeof(url));

        handle_request(client_fd, url);
    }
}

int main() {
    int sockfd;
    char server_ip[256] = "127.0.0.1";
    int server_port = 8080;

    sockfd = create_socket(server_ip, server_port);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    listen_for_connections(sockfd);

    return 0;
}