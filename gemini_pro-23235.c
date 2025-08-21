//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

// Define the port number
#define PORT 8080

// Define the maximum number of clients
#define MAX_CLIENTS 100

// Define the maximum buffer size
#define MAX_BUFFER_SIZE 1024

// Define the thread function
void *thread_function(void *arg);

// Define the main function
int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set the socket options
    int opt = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)) < 0) {
        perror("setsockopt");
        return EXIT_FAILURE;
    }

    // Bind the socket to the port
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for connections
    if (listen(sockfd, MAX_CLIENTS) < 0) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Create a thread pool
    pthread_t thread_pool[MAX_CLIENTS];
    int thread_index = 0;

    // Accept connections
    while (1) {
        // Accept a connection
        int newsockfd = accept(sockfd, NULL, NULL);
        if (newsockfd < 0) {
            perror("accept");
            continue;
        }

        // Create a new thread to handle the connection
        pthread_create(&thread_pool[thread_index++], NULL, thread_function, (void *)newsockfd);

        // Increment the thread index
        if (thread_index == MAX_CLIENTS) {
            thread_index = 0;
        }
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}

// Define the thread function
void *thread_function(void *arg) {
    // Get the newsockfd
    int newsockfd = (int)arg;

    // Read the request
    char request[MAX_BUFFER_SIZE];
    memset(request, 0, MAX_BUFFER_SIZE);
    if (read(newsockfd, request, MAX_BUFFER_SIZE) < 0) {
        perror("read");
        close(newsockfd);
        pthread_exit(NULL);
    }

    // Parse the request
    char *method = strtok(request, " ");
    char *path = strtok(NULL, " ");
    char *http_version = strtok(NULL, "\r\n");

    // Send the response
    char response[MAX_BUFFER_SIZE];
    memset(response, 0, MAX_BUFFER_SIZE);
    sprintf(response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<h1>Hello, World!</h1>");
    if (write(newsockfd, response, strlen(response)) < 0) {
        perror("write");
        close(newsockfd);
        pthread_exit(NULL);
    }

    // Close the connection
    close(newsockfd);

    // Exit the thread
    pthread_exit(NULL);
}