//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10

struct client_info {
    int sockfd;
    char name[20];
    int score;
};

int num_clients = 0;
struct client_info clients[MAX_CLIENTS];

void *handle_client(void *arg) {
    int sockfd = *(int *)arg;
    char buffer[1024];
    int n;

    // Receive client's name
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n < 0) {
        perror("recv");
        close(sockfd);
        pthread_exit(NULL);
    }
    strcpy(clients[num_clients].name, buffer);

    // Send welcome message
    strcpy(buffer, "Welcome to the online examination system!");
    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n < 0) {
        perror("send");
        close(sockfd);
        pthread_exit(NULL);
    }

    // Send questions
    for (int i = 0; i < 10; i++) {
        strcpy(buffer, "Question ");
        char question[100];
        sprintf(question, "%d: What is the capital of France?", i + 1);
        strcat(buffer, question);
        n = send(sockfd, buffer, strlen(buffer), 0);
        if (n < 0) {
            perror("send");
            close(sockfd);
            pthread_exit(NULL);
        }

        // Receive answer
        n = recv(sockfd, buffer, sizeof(buffer), 0);
        if (n < 0) {
            perror("recv");
            close(sockfd);
            pthread_exit(NULL);
        }

        // Check answer
        if (strcmp(buffer, "Paris") == 0) {
            clients[num_clients].score++;
        }
    }

    // Send score
    strcpy(buffer, "Your score is ");
    char score[10];
    sprintf(score, "%d", clients[num_clients].score);
    strcat(buffer, score);
    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n < 0) {
        perror("send");
        close(sockfd);
        pthread_exit(NULL);
    }

    // Close socket
    close(sockfd);
    pthread_exit(NULL);
}

int main() {
    int sockfd, newsockfd, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    pthread_t tid;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind socket to server address
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    // Accept incoming connections
    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("accept");
            continue;
        }

        // Create a new thread to handle the client
        pthread_create(&tid, NULL, handle_client, &newsockfd);

        // Add the client to the list of clients
        clients[num_clients].sockfd = newsockfd;
        num_clients++;
    }

    // Close socket
    close(sockfd);
    return 0;
}