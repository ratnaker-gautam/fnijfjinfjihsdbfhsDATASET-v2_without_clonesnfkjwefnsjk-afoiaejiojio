//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <signal.h>

#define BUFFER_SIZE 1024

void* handle_connection(void* arg) {
    int sockfd = (int) arg;
    char buffer[BUFFER_SIZE];

    while (1) {
        int n = read(sockfd, buffer, BUFFER_SIZE);
        if (n < 0) {
            perror("read");
            break;
        }
        printf("%s\n", buffer);
    }

    close(sockfd);
    return NULL;
}

int main() {
    int listenfd, newfd;
    struct sockaddr_in server;
    struct sigaction sa;

    memset(&server, '0', sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8888);

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd < 0) {
        perror("socket");
        exit(1);
    }

    if (bind(listenfd, (struct sockaddr*) &server, sizeof(server)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(listenfd, 5) < 0) {
        perror("listen");
        exit(1);
    }

    sa.sa_handler = SIG_IGN;
    sa.sa_flags = 0;
    sigaction(SIGCHLD, &sa, NULL);

    pthread_t thread;
    pthread_create(&thread, NULL, handle_connection, (void*) listenfd);

    int client_fd = accept(listenfd, NULL, NULL);
    if (client_fd < 0) {
        perror("accept");
        exit(1);
    }

    close(listenfd);

    while (1) {
        char buffer[BUFFER_SIZE];
        fgets(buffer, BUFFER_SIZE, stdin);

        if (write(client_fd, buffer, strlen(buffer)) < 0) {
            perror("write");
            exit(1);
        }

        if (strcmp(buffer, "exit\n") == 0) {
            break;
        }
    }

    close(client_fd);
    pthread_join(thread, NULL);
    return 0;
}