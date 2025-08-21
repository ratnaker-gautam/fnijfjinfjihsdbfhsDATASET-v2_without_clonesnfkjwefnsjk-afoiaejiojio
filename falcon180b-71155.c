//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX 100
#define PORT 8080
#define SA struct sockaddr

int sockfd, newsockfd, clilen, sd;
char buffer[MAX];
struct sockaddr_in serv_addr, cli_addr;

void *thread(void *ptr) {
    char *message = (char *) ptr;
    send(newsockfd, message, strlen(message), 0);
    close(newsockfd);
}

int main() {
    int opt = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (SA *) &serv_addr, sizeof(serv_addr)) < 0) {
        printf("Bind failed");
        exit(1);
    }

    listen(sockfd, 5);

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (SA *) &cli_addr, &clilen);

        if (newsockfd < 0) {
            printf("Error on accept");
        }
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, thread, (void *) "Hello from server");
        close(newsockfd);
    }

    return 0;
}