//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BACKLOG 10

int sockfd;
struct sockaddr_in servaddr;

void *thread(void *arg) {
    while(1) {
        char buffer[1024];
        memset(buffer, 0, sizeof(buffer));
        recv(sockfd, buffer, sizeof(buffer), 0);
        // Handle incoming message
        printf("Received: %s\n", buffer);
    }
}

int main() {
    int opt = 1;
    int addrlen = sizeof(servaddr);
    char *message = "Smart home light control system\r\n";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    if(setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        printf("Error setting socket option\n");
        exit(1);
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    if(bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    if(listen(sockfd, BACKLOG) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server started on port %d\n", PORT);

    while(1) {
        int client_sockfd = accept(sockfd, (struct sockaddr *)&servaddr, (socklen_t*)&addrlen);
        if(client_sockfd < 0) {
            printf("Error accepting connection\n");
            exit(1);
        }

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, thread, (void *)&client_sockfd);
    }

    close(sockfd);
    return 0;
}