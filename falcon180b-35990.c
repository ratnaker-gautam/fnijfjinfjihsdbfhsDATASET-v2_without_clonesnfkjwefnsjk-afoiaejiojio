//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/time.h>

#define PORT 8080
#define BACKLOG 10
#define MAXLINE 1024

void error_handling(char* message);
void* handle_client(void* arg);

int main(int argc, char* argv[]) {
    int listen_fd, conn_fd;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    int addrlen = sizeof(cli_addr);

    if ((listen_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error_handling("socket failed");
    }

    if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        error_handling("setsockopt");
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        error_handling("bind failed");
    }

    if (listen(listen_fd, BACKLOG) < 0) {
        error_handling("listen");
    }

    printf("Server is running on port %d\n", PORT);

    while (1) {
        if ((conn_fd = accept(listen_fd, (struct sockaddr*)&cli_addr, (socklen_t*)&addrlen)) < 0) {
            error_handling("accept");
        }

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void*)&conn_fd);
    }

    return 0;
}

void error_handling(char* message) {
    perror(message);
    exit(1);
}

void* handle_client(void* arg) {
    int conn_fd = *((int*) arg);
    char buffer[MAXLINE];

    while (1) {
        memset(buffer, 0, sizeof(buffer));

        if (recv(conn_fd, buffer, MAXLINE, 0) <= 0) {
            break;
        }

        printf("Received message: %s\n", buffer);

        if (strcmp(buffer, "quit") == 0) {
            break;
        }
    }

    close(conn_fd);
    return NULL;
}