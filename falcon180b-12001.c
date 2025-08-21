//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX 100
#define PORT 8080
#define SA struct sockaddr

int sockfd;
char message[MAX];
int addrlen;
struct sockaddr_in servaddr;

void *thread(void *arg) {
    char *response = (char *) arg;
    send(sockfd, response, strlen(response), 0);
    close(sockfd);
}

int main() {
    int newsockfd;
    char buffer[MAX];
    pthread_t threadid;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("socket creation failed");
        exit(0);
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (SA *) &servaddr, sizeof(servaddr)) < 0) {
        printf("bind failed");
        exit(0);
    }

    if (listen(sockfd, 3) < 0) {
        printf("listen failed");
        exit(0);
    }

    while (1) {
        addrlen = sizeof(servaddr);
        newsockfd = accept(sockfd, (SA *) &servaddr, &addrlen);

        if (newsockfd < 0) {
            printf("accept failed");
            exit(0);
        }

        pthread_create(&threadid, NULL, thread, buffer);
        pthread_join(threadid, NULL);
    }
}