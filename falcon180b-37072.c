//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <semaphore.h>
#include <pthread.h>
#include <sys/time.h>

#define MAX 100
#define PORT 8080

int sockfd, newsockfd, clilen;
char buffer[MAX];
struct sockaddr_in serv_addr, cli_addr;
int opt = 1;

void *thread(void *ptr) {
    char *message = (char *)ptr;
    int n;

    n = write(newsockfd, message, strlen(message));
    if (n < 0)
        error("ERROR writing to socket");

    close(newsockfd);
    return NULL;
}

int main() {
    int addrlen = sizeof(cli_addr);
    char *message = "Welcome to the server!";
    pthread_t thread_id;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("ERROR opening socket");
    }

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error("ERROR on binding");
    }

    if (listen(sockfd, 5) < 0) {
        error("ERROR on listening");
    }

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t *)&addrlen);
        if (newsockfd < 0) {
            error("ERROR on accept");
        }

        pthread_create(&thread_id, NULL, thread, (void *)message);
        pthread_join(thread_id, NULL);
        close(newsockfd);
    }

    return 0;
}