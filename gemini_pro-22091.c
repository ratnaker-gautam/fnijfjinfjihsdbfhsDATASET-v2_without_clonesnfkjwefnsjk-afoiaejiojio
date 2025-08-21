//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"
#define BUFFER_SIZE 1024

int main() {
    // Create a socket for communication
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Set the server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error connecting to server");
        exit(EXIT_FAILURE);
    }

    // Send a request to the server for the speed test
    char *request = "GET /speedtest HTTP/1.1\r\n\r\n";
    if (send(sockfd, request, strlen(request), 0) < 0) {
        perror("Error sending request to server");
        exit(EXIT_FAILURE);
    }

    // Receive the response from the server
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    if (recv(sockfd, buffer, BUFFER_SIZE, 0) < 0) {
        perror("Error receiving response from server");
        exit(EXIT_FAILURE);
    }

    // Parse the response to get the download speed
    char *start_tag = strstr(buffer, "<download>");
    char *end_tag = strstr(buffer, "</download>");
    if (start_tag == NULL || end_tag == NULL) {
        perror("Error parsing response from server");
        exit(EXIT_FAILURE);
    }

    char *speed_str = start_tag + strlen("<download>");
    double speed = atof(speed_str);

    // Print the download speed
    printf("Download speed: %f Mbps\n", speed);

    // Close the socket
    close(sockfd);

    return 0;
}