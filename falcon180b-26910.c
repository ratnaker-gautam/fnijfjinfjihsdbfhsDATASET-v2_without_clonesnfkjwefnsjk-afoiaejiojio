//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

#define BUFFER_SIZE 1024
#define PORT 25

struct sockaddr_in server_addr;
int sockfd;

void *send_message(void *arg) {
    char *message = (char *) arg;
    send(sockfd, message, strlen(message), 0);
    printf("Message sent: %s\n", message);
    pthread_exit(0);
}

int main() {
    char *message = "Hello World!";
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, send_message, message);

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(sockfd, buffer, BUFFER_SIZE, 0);
        if (bytes_received == 0) {
            printf("Connection closed by server\n");
            break;
        } else if (bytes_received == -1) {
            printf("Error receiving data\n");
            exit(1);
        }
        printf("Received message: %s\n", buffer);
    }

    close(sockfd);
    return 0;
}