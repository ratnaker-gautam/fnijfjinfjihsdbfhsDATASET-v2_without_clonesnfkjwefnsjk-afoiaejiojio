//Falcon2-11B DATASET v1.0 Category: Smart home automation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <time.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_CONNECTIONS 5
#define PORT 5000
#define BACKLOG 10
#define BUF_SIZE 1024
#define TRUE 1
#define FALSE 0

struct connection {
    int sockfd;
    struct sockaddr_in clientaddr;
};

void *handle_client(void *connection_data) {
    struct connection *connection = (struct connection *) connection_data;
    int len;
    char buffer[BUF_SIZE];
    int c;
    int result;

    printf("Connection from %s:%d established\n", 
           inet_ntoa(connection->clientaddr.sin_addr), ntohs(connection->clientaddr.sin_port));

    while (1) {
        c = read(connection->sockfd, buffer, BUF_SIZE);
        if (c < 0) {
            perror("Read error");
            break;
        }
        buffer[c] = '\0';
        printf("Received: %s\n", buffer);
        len = strlen(buffer);
        result = sendto(connection->sockfd, buffer, len, 0, (struct sockaddr *) &connection->clientaddr, sizeof(connection->clientaddr));
        if (result < 0) {
            perror("Write error");
            break;
        }
    }
    printf("Connection from %s:%d closed\n", 
           inet_ntoa(connection->clientaddr.sin_addr), ntohs(connection->clientaddr.sin_port));
    close(connection->sockfd);
    free(connection);
}

void *handle_server(void *connection_data) {
    int sockfd;
    struct sockaddr_in serveraddr;
    int len;
    int portno;
    pthread_t threads[MAX_CONNECTIONS];
    struct connection connections[MAX_CONNECTIONS];

    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_addr.s_addr = INADDR_ANY;
    serveraddr.sin_port = htons(PORT);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    if (bind(sockfd, (struct sockaddr *) &serveraddr, sizeof(serveraddr)) < 0) {
        perror("Error on binding");
        exit(EXIT_FAILURE);
    }

    len = sizeof(serveraddr);
    if (listen(sockfd, BACKLOG) < 0) {
        perror("Error on listen");
        exit(EXIT_FAILURE);
    }

    portno = ntohs(serveraddr.sin_port);

    while (TRUE) {
        printf("Waiting for connections...\n");
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            connections[i].sockfd = -1;
            pthread_create(&threads[i], NULL, handle_client, (void *) &connections[i]);
        }
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            if (connections[i].sockfd >= 0) {
                printf("Client %d connected\n", i);
                break;
            }
        }
    }
}

int main(int argc, char *argv[]) {
    pthread_t server;

    printf("Smart home automation server starting...\n");
    pthread_create(&server, NULL, handle_server, NULL);
    printf("Server thread created. Exiting main...\n");
    pthread_join(server, NULL);
    printf("Main thread joined with server thread. Exiting program...\n");
    return 0;
}