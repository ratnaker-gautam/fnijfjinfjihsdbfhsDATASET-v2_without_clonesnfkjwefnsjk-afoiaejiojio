//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define MAX 100

int socket_fd;
struct sockaddr_in server_addr;
int opt = 1;
char buffer[MAX];

void *thread_function(void *param) {
    char *message = (char *) param;
    send(socket_fd, message, strlen(message), 0);
    close(socket_fd);
    return NULL;
}

int main() {
    pthread_t thread_id;
    int client_socket;
    char message[MAX];

    socket_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (socket_fd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(socket_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    while (1) {
        memset(buffer, 0, MAX);
        if (recv(socket_fd, buffer, MAX, 0) <= 0) {
            printf("Disconnected from server\n");
            close(socket_fd);
            exit(1);
        }
        printf("Received message: %s\n", buffer);

        pthread_create(&thread_id, NULL, thread_function, (void *) message);
    }

    return 0;
}