//GEMINI-pro DATASET v1.0 Category: Network Ping Test ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_THREADS 10

struct thread_data {
    char *ip_address;
    int thread_id;
};

void *ping_thread(void *data) {
    struct thread_data *thread_data = (struct thread_data *)data;
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    if (inet_pton(AF_INET, thread_data->ip_address, &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    // Send a ping request
    strcpy(buffer, "HEAD / HTTP/1.1\r\nHost: ");
    strcat(buffer, thread_data->ip_address);
    strcat(buffer, "\r\n\r\n");
    if (sendto(sockfd, buffer, strlen(buffer), 0, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("sendto");
        exit(EXIT_FAILURE);
    }

    // Receive a ping response
    memset(buffer, 0, sizeof(buffer));
    if (recvfrom(sockfd, buffer, sizeof(buffer), 0, NULL, NULL) <= 0) {
        perror("recvfrom");
        exit(EXIT_FAILURE);
    }

    // Check the ping response
    if (strstr(buffer, "HTTP/1.1 200 OK") != NULL) {
        printf("Thread %d: Ping to %s successful\n", thread_data->thread_id, thread_data->ip_address);
    } else {
        printf("Thread %d: Ping to %s failed\n", thread_data->thread_id, thread_data->ip_address);
    }

    // Close the socket
    close(sockfd);

    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <ip address 1> <ip address 2> ... <ip address n>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int num_threads = argc - 1;
    if (num_threads > MAX_THREADS) {
        fprintf(stderr, "Error: Maximum number of threads exceeded. Please specify up to %d IP addresses.\n", MAX_THREADS);
        exit(EXIT_FAILURE);
    }

    pthread_t threads[MAX_THREADS];
    struct thread_data thread_data[MAX_THREADS];

    // Create a thread for each IP address
    for (int i = 0; i < num_threads; i++) {
        thread_data[i].ip_address = argv[i + 1];
        thread_data[i].thread_id = i + 1;
        if (pthread_create(&threads[i], NULL, ping_thread, &thread_data[i]) != 0) {
            perror("pthread_create");
            exit(EXIT_FAILURE);
        }
    }

    // Join all threads
    for (int i = 0; i < num_threads; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            perror("pthread_join");
            exit(EXIT_FAILURE);
        }
    }

    return EXIT_SUCCESS;
}