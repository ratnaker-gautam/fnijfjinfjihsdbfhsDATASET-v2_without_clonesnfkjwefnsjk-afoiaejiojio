//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <string.h>

// Structure for TCP connection
struct conn_info {
    int sockfd;
    int remote_addr;
    char* remote_name;
};

// Structure for HTTP request
struct req_info {
    int req_type;
    char* method;
    char* uri;
    char* version;
    char* body;
};

int main() {
    // Create socket
    int sockfd;
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Prepare the server's address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80); // The port of the server
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // The IP address of the server

    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        exit(EXIT_FAILURE);
    }

    // Accept client connection
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    if ((sockfd = accept(sockfd, (struct sockaddr*)&client_addr, &client_len)) < 0) {
        perror("Accepting client connection failed");
        exit(EXIT_FAILURE);
    }

    // Proxy the request
    char buffer[1024];
    int num_bytes = read(sockfd, buffer, 1024);
    if (num_bytes <= 0) {
        perror("Reading from client failed");
        exit(EXIT_FAILURE);
    }

    printf("Received HTTP request:\n");
    printf("Request Type: %d\n", buffer[0]);
    printf("Method: %s\n", &buffer[1]);
    printf("URI: %s\n", &buffer[5]);
    printf("Version: %s\n", &buffer[13]);
    printf("Body: %s\n", &buffer[14]);

    // Send request to server
    char req_buffer[1024];
    req_buffer[0] = buffer[0];
    strncpy(req_buffer + 1, buffer + 1, 4);
    strncpy(req_buffer + 5, buffer + 5, 5);
    strncpy(req_buffer + 10, buffer + 10, 5);
    strncpy(req_buffer + 14, buffer + 14, strlen(buffer + 14) - 1);

    // Send request to server
    if (send(sockfd, req_buffer, strlen(req_buffer), 0) < 0) {
        perror("Sending request to server failed");
        exit(EXIT_FAILURE);
    }

    // Receive response from server
    memset(buffer, 0, sizeof(buffer));
    num_bytes = read(sockfd, buffer, sizeof(buffer));
    if (num_bytes <= 0) {
        perror("Reading response from server failed");
        exit(EXIT_FAILURE);
    }

    printf("Received HTTP response:\n");
    printf("Status: %d\n", buffer[0]);
    printf("Message: %s\n", &buffer[1]);
    printf("Headers: %s\n", &buffer[5]);
    printf("Body: %s\n", &buffer[14]);

    // Send response to client
    memset(buffer, 0, sizeof(buffer));
    strncpy(buffer, &buffer[5], 5);
    strncpy(buffer + 5, "HTTP/1.1 200 OK\r\n", 14);
    strncpy(buffer + 19, "Content-Length: 13\r\n\r\n", 27);
    strncpy(buffer + 46, "This is a response.\r\n", 16);

    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("Sending response to client failed");
        exit(EXIT_FAILURE);
    }

    // Close connections
    close(sockfd);
    close(sockfd);

    return 0;
}