//GPT-4o-mini DATASET v1.0 Category: Building a HTTP Client ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define MAX_THREADS 5
#define BUFFER_SIZE 4096
#define PORT 80

typedef struct {
    char *host;
    char *path;
} HttpRequest;

void *http_get(void *arg) {
    HttpRequest *request = (HttpRequest *)arg;
    int sock;
    struct sockaddr_in server_address;
    char request_buffer[BUFFER_SIZE];
    char response_buffer[BUFFER_SIZE];
    
    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        pthread_exit(NULL);
    }

    // Set server address struct
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    if (inet_pton(AF_INET, request->host, &server_address.sin_addr) <= 0) {
        perror("Invalid address/ Address not supported");
        close(sock);
        pthread_exit(NULL);
    }

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Connection failed");
        close(sock);
        pthread_exit(NULL);
    }

    // Create HTTP GET request
    snprintf(request_buffer, sizeof(request_buffer), "GET %s HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n", request->path, request->host);

    // Send the request
    send(sock, request_buffer, strlen(request_buffer), 0);

    // Receive the response
    int bytes_received;
    while ((bytes_received = recv(sock, response_buffer, sizeof(response_buffer) - 1, 0)) > 0) {
        response_buffer[bytes_received] = '\0';
        printf("Response from %s: \n%s\n", request->host, response_buffer);
    }

    // Closing the socket
    close(sock);
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <host1> <path1> [<host2> <path2> ... <hostN> <pathN>]\n", argv[0]);
        return EXIT_FAILURE;
    }

    pthread_t threads[MAX_THREADS];
    HttpRequest requests[MAX_THREADS];
    int num_requests = (argc - 1) / 2;

    // Create threads for each request
    for (int i = 0; i < num_requests; i++) {
        if (i >= MAX_THREADS) {
            fprintf(stderr, "Exceeded maximum thread limit of %d\n", MAX_THREADS);
            break;
        }
        requests[i].host = argv[2 * i + 1];
        requests[i].path = argv[2 * i + 2];

        if (pthread_create(&threads[i], NULL, http_get, (void *)&requests[i]) != 0) {
            perror("Failed to create thread");
            return EXIT_FAILURE;
        }
    }

    // Join threads
    for (int i = 0; i < num_requests && i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return EXIT_SUCCESS;
}