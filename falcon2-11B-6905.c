//Falcon2-11B DATASET v1.0 Category: Smart home light control ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define PORT 8080
#define BUFSIZE 1024
#define MAX_CONNECTIONS 10

sem_t sem;

void* server(void* arg) {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    int addrlen = sizeof(cli_addr);
    char buffer[BUFSIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    if (listen(sockfd, MAX_CONNECTIONS) < 0) {
        perror("ERROR on listen");
        exit(1);
    }

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &addrlen);
        if (newsockfd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        printf("New connection from: %s\n", inet_ntoa(cli_addr.sin_addr));

        while (1) {
            bzero(buffer, BUFSIZE);
            read(newsockfd, buffer, BUFSIZE);
            if (strncmp(buffer, "turn on", 7) == 0) {
                printf("Turning on light...\n");
                break;
            } else if (strncmp(buffer, "turn off", 7) == 0) {
                printf("Turning off light...\n");
                break;
            } else if (strncmp(buffer, "get status", 10) == 0) {
                printf("Light status: %s\n", "on"? "on" : "off");
                break;
            }
        }

        printf("Closing connection...\n");
        close(newsockfd);
    }

    close(sockfd);
    pthread_exit(NULL);
}

int main() {
    sem_init(&sem, 0, 1);

    pthread_t thread;
    pthread_create(&thread, NULL, server, NULL);

    while (1) {
        sem_wait(&sem);
        printf("Waiting for new connection...\n");
        sem_post(&sem);
    }

    pthread_join(thread, NULL);

    return 0;
}