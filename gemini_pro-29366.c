//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <pthread.h>
#include <signal.h>
#include <errno.h>

#define PORT 8080

void error(char *msg) {
    perror(msg);
    exit(1);
}

void *client_handler(void *sockfd) {
    int client_sockfd = *(int*)sockfd;
    char buffer[1024];
    int n;
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        n = read(client_sockfd, buffer, sizeof(buffer));
        if (n == 0) {
            printf("Client disconnected.\n");
            close(client_sockfd);
            pthread_exit(NULL);
        } else if (n == -1) {
            error("Error reading from client.");
        } else {
            printf("Client: %s\n", buffer);
            n = write(client_sockfd, buffer, strlen(buffer));
            if (n == -1) {
                error("Error writing to client.");
            }
        }
    }
}

int main() {
    int server_sockfd, client_sockfd, client_len;
    struct sockaddr_in server_addr, client_addr;
    pthread_t tid;

    server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd == -1) {
        error("Error creating socket.");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        error("Error binding socket.");
    }

    if (listen(server_sockfd, 5) == -1) {
        error("Error listening.");
    }

    printf("Server is listening on port %d.\n", PORT);

    while (1) {
        client_len = sizeof(client_addr);
        client_sockfd = accept(server_sockfd, (struct sockaddr *)&client_addr, &client_len);
        if (client_sockfd == -1) {
            error("Error accepting connection.");
        }
        printf("Client connected from %s:%d.\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        if (pthread_create(&tid, NULL, client_handler, &client_sockfd) != 0) {
            error("Error creating thread.");
        }
    }

    close(server_sockfd);

    return 0;
}