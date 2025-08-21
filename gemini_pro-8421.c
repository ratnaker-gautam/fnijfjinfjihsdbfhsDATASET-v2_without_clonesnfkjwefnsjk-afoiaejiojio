//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

// A simple HTTP client that can send a GET request to a specified website and print the response.

int main() {
    // The website to send the GET request to.
    char* website = "example.com";

    // The port to connect to.
    int port = 80;

    // Create a socket.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    } else {
        printf("Socket created successfully!\n");
    }

    // Set up the socket address.
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(website);

    // Connect to the server.
    int connect_status = connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr));
    if (connect_status == -1) {
        perror("connect");
        exit(1);
    } else {
        printf("Connected to the server successfully!\n");
    }

    // Send the GET request.
    char* get_request = "GET / HTTP/1.1\r\nHost: example.com\r\nConnection: close\r\n\r\n";
    int send_status = send(sockfd, get_request, strlen(get_request), 0);
    if (send_status == -1) {
        perror("send");
        exit(1);
    } else {
        printf("GET request sent successfully!\n");
    }

    // Receive the response.
    char response[4096];
    int recv_status = recv(sockfd, response, sizeof(response), 0);
    if (recv_status == -1) {
        perror("recv");
        exit(1);
    } else {
        printf("Response received successfully!\n");
    }

    // Print the response.
    printf("%s", response);

    // Close the socket.
    close(sockfd);

    return 0;
}