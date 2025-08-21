//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <sys/time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
#include <pthread.h>

#define PORT 8080
#define BACKLOG 10

int sockfd, newsockfd;
struct sockaddr_in serv_addr, cli_addr;
int opt = 1;
int addrlen = sizeof(cli_addr);
char buffer[1024];

void *thread(void *ptr) {
    char *message = (char *) ptr;
    send(newsockfd, message, strlen(message), 0);
}

int main(int argc, char *argv[]) {
    char *message = "Smart Home Light Control Program";
    int valread, sd;
    pthread_t thread_id;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("socket failed");
        exit(EXIT_FAILURE);
    }

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        printf("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, BACKLOG) < 0) {
        printf("listen failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &addrlen);
        if (newsockfd < 0) {
            printf("accept failed");
            exit(EXIT_FAILURE);
        }

        pthread_create(&thread_id, NULL, thread, message);
        pthread_join(thread_id, NULL);

        close(newsockfd);
    }

    return 0;
}