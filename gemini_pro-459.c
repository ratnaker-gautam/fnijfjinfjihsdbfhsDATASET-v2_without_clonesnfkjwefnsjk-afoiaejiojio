//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Create a socket.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Connect to the server.
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(80);
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        perror("inet_pton");
        return EXIT_FAILURE;
    }
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Send a request to the server.
    char request[] = "GET / HTTP/1.1\r\nHost: 127.0.0.1\r\nConnection: close\r\n\r\n";
    if (send(sockfd, request, strlen(request), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive a response from the server.
    char response[4096];
    int n = recv(sockfd, response, sizeof(response), 0);
    if (n < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Close the socket.
    close(sockfd);

    // Parse the response.
    char *status_line = strtok(response, "\r\n");
    if (status_line == NULL) {
        fprintf(stderr, "Invalid response from server.\n");
        return EXIT_FAILURE;
    }

    // Check the status code.
    char *status_code = strtok(status_line, " ");
    if (status_code == NULL) {
        fprintf(stderr, "Invalid response from server.\n");
        return EXIT_FAILURE;
    }

    int code = atoi(status_code);
    if (code != 200) {
        fprintf(stderr, "Server returned error code %d.\n", code);
        return EXIT_FAILURE;
    }

    // Print the response.
    printf("%s\n", response);

    return EXIT_SUCCESS;
}