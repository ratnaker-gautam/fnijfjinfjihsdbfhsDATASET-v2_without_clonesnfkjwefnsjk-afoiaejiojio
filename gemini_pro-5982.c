//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

// Server-side code
void *server(void *arg) {
    int sockfd = *(int *)arg;
    char buffer[1024];
    while (1) {
        int n = read(sockfd, buffer, 1024);
        if (n <= 0) {
            perror("Error reading from socket");
            exit(1);
        }
        printf("Received: %s\n", buffer);
        write(sockfd, buffer, n);
    }
    close(sockfd);
    return NULL;
}

// Client-side code
void *client(void *arg) {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error connecting to server");
        exit(1);
    }
    char buffer[1024];
    while (1) {
        printf("Enter message: ");
        fgets(buffer, 1024, stdin);
        int n = write(sockfd, buffer, strlen(buffer));
        if (n <= 0) {
            perror("Error writing to socket");
            exit(1);
        }
        n = read(sockfd, buffer, 1024);
        if (n <= 0) {
            perror("Error reading from socket");
            exit(1);
        }
        printf("Received: %s\n", buffer);
    }
    close(sockfd);
    return NULL;
}

int main() {
    pthread_t server_thread, client_thread;
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }
    if (listen(sockfd, 5) < 0) {
        perror("Error listening on socket");
        exit(1);
    }
    pthread_create(&server_thread, NULL, server, (void *)&sockfd);
    pthread_create(&client_thread, NULL, client, NULL);
    pthread_join(server_thread, NULL);
    pthread_join(client_thread, NULL);
    close(sockfd);
    return 0;
}