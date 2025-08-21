//Falcon-180B DATASET v1.0 Category: Network Ping Test ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_THREADS 10
#define PORT 80
#define IP_ADDRESS "www.google.com"

int thread_count = 0;
pthread_t threads[MAX_THREADS];

void *ping_thread(void *arg) {
    int sockfd;
    struct sockaddr_in server_addr;
    int addrlen = sizeof(server_addr);
    char buffer[1024];
    int bytes_received;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Thread %d: Error creating socket\n", thread_count);
        pthread_exit(NULL);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, IP_ADDRESS, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, addrlen) == -1) {
        printf("Thread %d: Error connecting to server\n", thread_count);
        close(sockfd);
        pthread_exit(NULL);
    }

    send(sockfd, "GET / HTTP/1.0\r\nHost: www.google.com\r\n\r\n", strlen("GET / HTTP/1.0\r\nHost: www.google.com\r\n\r\n"), 0);

    bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
    if (bytes_received > 0) {
        printf("Thread %d: Received %d bytes from server\n", thread_count, bytes_received);
    } else {
        printf("Thread %d: Error receiving data from server\n", thread_count);
    }

    close(sockfd);
    pthread_exit(NULL);
}

int main() {
    int i;
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, ping_thread, NULL);
        thread_count++;
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}