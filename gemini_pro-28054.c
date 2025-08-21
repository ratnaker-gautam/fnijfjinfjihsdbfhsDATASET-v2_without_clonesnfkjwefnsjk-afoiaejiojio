//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netdb.h>
#include <arpa/inet.h>

// Define the maximum buffer size for the HTTP request and response
#define MAX_BUFFER_SIZE 4096

// Define the HTTP request method
#define HTTP_GET "GET"

// Define the HTTP response status codes
#define HTTP_OK 200

// Define the HTTP header field names
#define CONTENT_LENGTH "Content-Length"
#define CONTENT_TYPE "Content-Type"

// Define the IP address of the HTTP server
#define SERVER_IP_ADDRESS "127.0.0.1"

// Define the port number of the HTTP server
#define SERVER_PORT 80

// Define the path of the HTTP request
#define REQUEST_PATH "/"

// Define the HTTP request string
#define REQUEST_STRING                                                                                     \
    HTTP_GET " " REQUEST_PATH " HTTP/1.1\r\n"                                                                 \
    "Host: " SERVER_IP_ADDRESS ":" TOSTRING(SERVER_PORT) "\r\n"                                                   \
    "\r\n"

// Convert a number to a string
#define TOSTRING(x) #x

// Main function
int main() {
    // Create a socket for the HTTP client
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Create a sockaddr_in structure for the HTTP server
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP_ADDRESS);

    // Connect to the HTTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Send the HTTP request to the HTTP server
    if (send(sockfd, REQUEST_STRING, strlen(REQUEST_STRING), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the HTTP response from the HTTP server
    char buffer[MAX_BUFFER_SIZE];
    int bytes_received = recv(sockfd, buffer, MAX_BUFFER_SIZE, 0);
    if (bytes_received == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Parse the HTTP response
    char *status_line = strtok(buffer, "\r\n");
    if (status_line == NULL) {
        perror("strtok");
        return EXIT_FAILURE;
    }

    // Check the HTTP response status code
    int status_code = atoi(status_line + 9);
    if (status_code != HTTP_OK) {
        fprintf(stderr, "HTTP error: %d\n", status_code);
        return EXIT_FAILURE;
    }

    // Parse the HTTP response headers
    char *header_line = NULL;
    while ((header_line = strtok(NULL, "\r\n")) != NULL) {
        // Parse the HTTP response header field name and value
        char *field_name = strtok(header_line, ": ");
        if (field_name == NULL) {
            perror("strtok");
            return EXIT_FAILURE;
        }

        char *field_value = strtok(NULL, "\r\n");
        if (field_value == NULL) {
            perror("strtok");
            return EXIT_FAILURE;
        }

        // Print the HTTP response header field name and value
        printf("%s: %s\n", field_name, field_value);
    }

    // Print the HTTP response body
    printf("\n%s", buffer + strlen(status_line) + strlen("\r\n") + strlen("\r\n"));

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}