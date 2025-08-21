//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>

#define TRUE   1
#define FALSE  0
#define PORT 8888

void die(char *msg) {
    perror(msg);
    exit(1);
}

int create_socket(int port) {
    int sockfd;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == 0) {
        die("socket failed");
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(port);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        die("bind failed");
    }

    return sockfd;
}

void *handle_client(void *arg) {
    int client_socket = *(int *) arg;
    char buffer[1024];

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        if (recv(client_socket, buffer, sizeof(buffer), 0) <= 0) {
            break;
        }
        printf("Client message: %s\n", buffer);
    }

    close(client_socket);
    pthread_exit(0);
}

int main() {
    int listen_socket, client_socket;
    struct sockaddr_in cli_addr;
    socklen_t clilen;
    pthread_t thread_id;

    listen_socket = create_socket(PORT);

    while (1) {
        clilen = sizeof(cli_addr);
        client_socket = accept(listen_socket, (struct sockaddr *)&cli_addr, &clilen);
        if (client_socket < 0) {
            die("accept failed");
        }

        printf("Client connected\n");
        pthread_create(&thread_id, NULL, handle_client, (void *)&client_socket);
        pthread_join(thread_id, NULL);
        close(client_socket);
    }

    return 0;
}