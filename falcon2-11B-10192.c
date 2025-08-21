//Falcon2-11B DATASET v1.0 Category: Website Uptime Monitor ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/time.h>

// Define constants
#define PORT 80
#define BUFFER_SIZE 1024
#define TIMEOUT 10

// Function prototypes
void send_request(int sockfd, char *url);
void receive_response(int sockfd, char *response);
void parse_response(char *response, int *status_code);
void handle_error(char *url, int status_code);
void print_status(int status_code);

// Main function
int main() {
    // Create socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error: Could not create socket\n");
        return 1;
    }

    // Set up socket options
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &(int){1}, sizeof(int)) < 0) {
        printf("Error: Failed to set socket option\n");
        return 1;
    }

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        printf("Error: Could not connect to server\n");
        return 1;
    }

    // Send request
    char url[BUFFER_SIZE];
    printf("Enter URL: ");
    fgets(url, BUFFER_SIZE, stdin);
    url[strcspn(url, "\n")] = '\0';
    send_request(sockfd, url);

    // Receive response
    char response[BUFFER_SIZE];
    receive_response(sockfd, response);

    // Parse response
    int status_code;
    parse_response(response, &status_code);

    // Handle error
    if (status_code!= 200) {
        handle_error(url, status_code);
    } else {
        print_status(status_code);
    }

    // Close socket
    close(sockfd);

    return 0;
}

// Function to send request to server
void send_request(int sockfd, char *url) {
    int n = strlen(url);
    if (n > BUFFER_SIZE - 1) {
        printf("Error: URL is too long\n");
        return;
    }

    char request[BUFFER_SIZE];
    snprintf(request, BUFFER_SIZE, "GET %s HTTP/1.1\r\n", url);
    send(sockfd, request, strlen(request), 0);
}

// Function to receive response from server
void receive_response(int sockfd, char *response) {
    char buffer[BUFFER_SIZE];
    int n;
    while ((n = read(sockfd, buffer, BUFFER_SIZE)) > 0) {
        response[n] = '\0';
        strcat(response, buffer);
    }
}

// Function to parse response and get status code
void parse_response(char *response, int *status_code) {
    char *line = strstr(response, "\r\n\r\n");
    if (line == NULL) {
        printf("Error: Could not parse response\n");
        return;
    }
    char *status_line = strstr(line, "HTTP/1.1 ");
    if (status_line == NULL) {
        printf("Error: Could not find status line\n");
        return;
    }
    *status_code = atoi(status_line + strlen("HTTP/1.1 "));
}

// Function to handle errors
void handle_error(char *url, int status_code) {
    printf("Error: Status code %d for %s\n", status_code, url);
}

// Function to print status code
void print_status(int status_code) {
    printf("Status code: %d\n", status_code);
}