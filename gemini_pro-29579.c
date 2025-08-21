//GEMINI-pro DATASET v1.0 Category: Encryption ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080

struct thread_args {
    int sockfd;
    char *key;
};

void *encrypt_thread(void *args) {
    struct thread_args *thread_args = (struct thread_args *)args;
    int sockfd = thread_args->sockfd;
    char *key = thread_args->key;

    char buffer[1024] = {0};
    while (read(sockfd, buffer, 1024) > 0) {
        for (int i = 0; i < strlen(buffer); i++) {
            buffer[i] ^= key[i % strlen(key)];
        }
        write(sockfd, buffer, strlen(buffer));
    }

    close(sockfd);
    return NULL;
}

int main() {
    int server_sockfd, client_sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;

    server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        return EXIT_FAILURE;
    }

    if (listen(server_sockfd, 5) < 0) {
        perror("listen");
        return EXIT_FAILURE;
    }

    while (1) {
        client_addr_len = sizeof(client_addr);
        client_sockfd = accept(server_sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_sockfd < 0) {
            perror("accept");
            continue;
        }

        char key[1024] = {0};
        if (read(client_sockfd, key, 1024) <= 0) {
            perror("read");
            close(client_sockfd);
            continue;
        }

        struct thread_args *thread_args = malloc(sizeof(struct thread_args));
        thread_args->sockfd = client_sockfd;
        thread_args->key = key;

        pthread_t thread;
        if (pthread_create(&thread, NULL, encrypt_thread, (void *)thread_args) != 0) {
            perror("pthread_create");
            close(client_sockfd);
            free(thread_args);
            continue;
        }

        pthread_detach(thread);
    }

    close(server_sockfd);
    return EXIT_SUCCESS;
}