//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <errno.h>
#include <time.h>
#include <pthread.h>

#define MAX_SIZE 1024
#define INTERVAL 5

void *monitor_signal_strength(void *arg) {
    char buffer[MAX_SIZE];
    struct sockaddr_in server_addr;
    int sockfd = *(int *) arg;

    while (1) {
        memset(buffer, 0, MAX_SIZE);
        recv(sockfd, buffer, MAX_SIZE, 0);
        printf("Signal strength: %s\n", buffer);
        sleep(INTERVAL);
    }

    return NULL;
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[MAX_SIZE];
    int addrlen = sizeof(server_addr);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *) &server_addr, addrlen) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, monitor_signal_strength, &sockfd);

    while (1) {
        memset(buffer, 0, MAX_SIZE);
        fgets(buffer, MAX_SIZE, stdin);
        send(sockfd, buffer, strlen(buffer), 0);
    }

    close(sockfd);
    return 0;
}