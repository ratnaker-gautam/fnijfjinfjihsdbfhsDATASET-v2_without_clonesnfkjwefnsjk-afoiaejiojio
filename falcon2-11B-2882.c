//Falcon2-11B DATASET v1.0 Category: Intrusion detection system ; Style: scalable
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <signal.h>
#include <stdlib.h>
#include <pthread.h>

#define PORT 8888
#define MAX_CONNECTIONS 10
#define BUFFER_SIZE 1024

int sockfd, n;
struct sockaddr_in server, client;
char buffer[BUFFER_SIZE];

void sig_handler(int signum) {
    if (signum == SIGINT) {
        printf("Exiting...\n");
        exit(0);
    }
}

int start_server() {
    struct sigaction sa;
    sa.sa_handler = sig_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("sigaction");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(sockfd, MAX_CONNECTIONS) == -1) {
        perror("listen");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);
    return sockfd;
}

void* client_thread(void* arg) {
    struct sockaddr_in client_addr;
    socklen_t client_addr_len;
    char ip[INET_ADDRSTRLEN];

    while (1) {
        client_addr_len = sizeof(client_addr);
        if ((n = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len)) == -1) {
            perror("accept");
            exit(1);
        }

        inet_ntop(AF_INET, &client_addr.sin_addr, ip, INET_ADDRSTRLEN);
        printf("Connected to %s:%d\n", ip, ntohs(client_addr.sin_port));

        if (write(n, "Welcome to the server!", sizeof("Welcome to the server!") - 1) == -1) {
            perror("write");
            exit(1);
        }

        if (read(n, buffer, BUFFER_SIZE) == -1) {
            perror("read");
            exit(1);
        }

        printf("Received: %s\n", buffer);

        close(n);
    }

    return NULL;
}

int main() {
    pthread_t thread;

    if (pthread_create(&thread, NULL, client_thread, NULL)!= 0) {
        perror("pthread_create");
        exit(1);
    }

    if (start_server() == -1) {
        perror("start_server");
        exit(1);
    }

    return 0;
}