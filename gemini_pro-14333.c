//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 8080
#define MAX_CLIENTS 10

typedef struct {
    int sockfd;
    char *name;
} client_t;

static pthread_t client_threads[MAX_CLIENTS];
static client_t clients[MAX_CLIENTS];
static int num_clients = 0;

static void *client_thread(void *arg) {
    int sockfd = *(int *)arg;
    char buffer[256];
    while (1) {
        int len = read(sockfd, buffer, sizeof(buffer));
        if (len <= 0) {
            break;
        }
        buffer[len - 1] = '\0';
        printf("%s: %s\n", clients[sockfd].name, buffer);
        for (int i = 0; i < num_clients; i++) {
            if (i == sockfd) {
                continue;
            }
            write(clients[i].sockfd, buffer, len);
        }
    }
    close(sockfd);
    for (int i = 0; i < num_clients; i++) {
        if (clients[i].sockfd == sockfd) {
            clients[i] = clients[num_clients - 1];
            num_clients--;
            break;
        }
    }
    pthread_exit(NULL);
}

static void start_server() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr(SERVER_IP);
    servaddr.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        exit(1);
    }
    if (listen(sockfd, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(1);
    }
    while (1) {
        int newsockfd = accept(sockfd, NULL, NULL);
        if (newsockfd < 0) {
            perror("accept");
            continue;
        }
        char name[256];
        int len = read(newsockfd, name, sizeof(name));
        if (len <= 0) {
            close(newsockfd);
            continue;
        }
        name[len - 1] = '\0';
        clients[num_clients].sockfd = newsockfd;
        clients[num_clients].name = strdup(name);
        num_clients++;
        pthread_create(&client_threads[num_clients - 1], NULL, client_thread, &newsockfd);
    }
    close(sockfd);
}

int main() {
    start_server();
    return 0;
}