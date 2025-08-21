//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define MAX_URLS 100
#define MAX_URL_LENGTH 1024
#define MAX_RESPONSE_LENGTH 1024

struct url_info {
    char url[MAX_URL_LENGTH];
    int status_code;
    char response_body[MAX_RESPONSE_LENGTH];
    struct timeval last_checked;
};

struct url_info urls[MAX_URLS];
int num_urls;

int main() {
    // Read URLs from a file
    FILE *fp = fopen("urls.txt", "r");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    char line[MAX_URL_LENGTH];
    while (fgets(line, MAX_URL_LENGTH, fp) != NULL) {
        if (num_urls >= MAX_URLS) {
            fprintf(stderr, "Error: Too many URLs\n");
            return EXIT_FAILURE;
        }

        strcpy(urls[num_urls].url, line);
        num_urls++;
    }

    fclose(fp);

    // Initialize sockets
    int sockfd;
    struct sockaddr_in servaddr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Error creating socket");
        return EXIT_FAILURE;
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(80);

    // Main loop
    while (1) {
        // Check each URL
        for (int i = 0; i < num_urls; i++) {
            // Connect to server
            if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
                perror("Error connecting to server");
                continue;
            }

            // Send HTTP request
            char request[MAX_URL_LENGTH + 100];
            sprintf(request, "GET %s HTTP/1.1\r\nHost: %s\r\n\r\n", urls[i].url, urls[i].url);
            if (send(sockfd, request, strlen(request), 0) < 0) {
                perror("Error sending request");
                continue;
            }

            // Receive HTTP response
            char response[MAX_RESPONSE_LENGTH];
            int bytes_received = recv(sockfd, response, MAX_RESPONSE_LENGTH, 0);
            if (bytes_received < 0) {
                perror("Error receiving response");
                continue;
            }

            // Parse HTTP response
            char *status_line = strtok(response, "\r\n");
            sscanf(status_line, "HTTP/1.1 %d", &urls[i].status_code);

            strcpy(urls[i].response_body, response);

            // Close connection
            close(sockfd);
        }

        // Sleep for 60 seconds
        sleep(60);
    }

    return EXIT_SUCCESS;
}