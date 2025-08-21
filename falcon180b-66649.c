//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024

void *thread_function(void *arg) {
    char *message = (char *) arg;
    printf("Thread received message: %s\n", message);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    pthread_t thread_id;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(8080);

    bind(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr));

    listen(server_socket, 3);

    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *) &client_addr, sizeof(client_addr));

        pthread_create(&thread_id, NULL, thread_function, (void *) "Client connected");

        while (1) {
            bzero(buffer, BUFFER_SIZE);
            read(client_socket, buffer, BUFFER_SIZE);

            if (strcmp(buffer, "exit") == 0) {
                break;
            }

            printf("Message from client: %s\n", buffer);

            write(client_socket, buffer, BUFFER_SIZE);
        }

        close(client_socket);
    }

    return 0;
}