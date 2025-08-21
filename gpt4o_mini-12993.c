//GPT-4o-mini DATASET v1.0 Category: Building a HTTP Client ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 80
#define BUFFER_SIZE 1024

// Function to handle HTTP request
void *http_request(void *arg) {
    int sockfd;
    struct sockaddr_in server_addr;
    char *hostname = (char *)arg;
    char request[BUFFER_SIZE], response[BUFFER_SIZE];

    // Creating socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        pthread_exit(NULL);
    }

    // Setting up server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(hostname);

    // Establishing connection to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to the server failed");
        close(sockfd);
        pthread_exit(NULL);
    }

    // Crafting a simple HTTP GET request
    snprintf(request, sizeof(request), "GET / HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n", hostname);

    // Sending the request
    send(sockfd, request, strlen(request), 0);

    // Receiving the response
    printf("Response from server:\n");
    while (1) {
        int bytes_received = recv(sockfd, response, BUFFER_SIZE - 1, 0);
        if (bytes_received <= 0) break;
        response[bytes_received] = '\0'; // Null-terminate the response
        printf("%s", response);
    }

    close(sockfd);
    pthread_exit(NULL);
}

// Driver function to create multiple threads for concurrent requests
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <hostname1> <hostname2> ... <hostnameN>\n", argv[0]);
        return EXIT_FAILURE;
    }

    pthread_t threads[argc - 1];

    for (int i = 1; i < argc; i++) {
        // Creating a thread for each hostname
        if (pthread_create(&threads[i - 1], NULL, http_request, argv[i]) != 0) {
            perror("Failed to create thread");
            return EXIT_FAILURE;
        }
    }

    // Joining all threads
    for (int i = 0; i < argc - 1; i++) {
        pthread_join(threads[i], NULL);
    }

    return EXIT_SUCCESS;
}