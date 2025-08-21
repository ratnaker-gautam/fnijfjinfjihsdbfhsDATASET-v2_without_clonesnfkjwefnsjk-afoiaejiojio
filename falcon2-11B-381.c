//Falcon2-11B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

pthread_t threads[3];
int sockfd, portno, n;
struct sockaddr_in serv_addr;

void* monitor_thread(void *threadid) {
    int connfd,n;
    char buffer[1024];

    printf("Thread %d: Starting\n", (int)threadid);

    connfd = socket(AF_INET, SOCK_STREAM, 0);

    if (connfd < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(connfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(EXIT_FAILURE);
    }

    if (listen(connfd, 3) < 0) {
        perror("ERROR on listening");
        exit(EXIT_FAILURE);
    }

    while(1) {
        n = sizeof(struct sockaddr_in);
        connfd = accept(connfd, (struct sockaddr *)&serv_addr, &n);
        if (connfd < 0) {
            perror("ERROR on accepting");
            exit(EXIT_FAILURE);
        }

        while(1) {
            n = read(connfd, buffer, 1024);
            if (n < 0) {
                perror("ERROR reading from socket");
                exit(EXIT_FAILURE);
            }

            printf("Thread %d: Received '%s'\n", (int)threadid, buffer);
            if(n == 0)
                break;
        }

        printf("Thread %d: Connection closed\n", (int)threadid);
        close(connfd);
    }

    return NULL;
}

int main() {
    int i;

    portno = 12345;

    printf("Starting monitor threads\n");

    for(i = 0; i < 3; i++) {
        if (pthread_create(&threads[i], NULL, monitor_thread, (void*)i)!= 0) {
            fprintf(stderr, "ERROR creating thread %d\n", i);
            exit(EXIT_FAILURE);
        }
    }

    for(i = 0; i < 3; i++) {
        if (pthread_join(threads[i], NULL)!= 0) {
            fprintf(stderr, "ERROR joining thread %d\n", i);
            exit(EXIT_FAILURE);
        }
    }

    printf("Monitor threads terminated\n");

    return 0;
}