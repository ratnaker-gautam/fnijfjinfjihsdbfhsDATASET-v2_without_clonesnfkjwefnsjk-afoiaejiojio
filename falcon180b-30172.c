//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <pthread.h>

#define MAX_LINE_SIZE 1024
#define MAX_THREADS 10

int num_threads = 0;
pthread_t threads[MAX_THREADS];

void *monitor_thread(void *arg) {
    int sockfd = *(int *) arg;

    char buffer[MAX_LINE_SIZE];
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        int bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);

        if (bytes_received <= 0) {
            break;
        }

        printf("Received %d bytes: %s", bytes_received, buffer);
    }

    close(sockfd);
    return NULL;
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(12345);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    connect(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr));

    char buffer[MAX_LINE_SIZE];
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        int bytes_received = recv(server_socket, buffer, sizeof(buffer), 0);

        if (bytes_received <= 0) {
            break;
        }

        printf("Received %d bytes: %s", bytes_received, buffer);
    }

    close(server_socket);
    return 0;
}