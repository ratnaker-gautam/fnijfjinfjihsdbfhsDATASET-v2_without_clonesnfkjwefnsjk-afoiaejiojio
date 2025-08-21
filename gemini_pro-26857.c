//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <pthread.h>

#define BUFSIZE 1024

int server_sock;
int client_sock;

struct sockaddr_in server_addr;
struct sockaddr_in client_addr;

void *client_thread(void *arg) {
    int client_sock = (int)arg;
    char buf[BUFSIZE];
    int len;

    while ((len = read(client_sock, buf, BUFSIZE)) > 0) {
        buf[len] = '\0';
        write(client_sock, buf, strlen(buf));
    }

    close(client_sock);
    pthread_exit(NULL);
}

int main() {
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock == -1) {
        perror("socket() failed");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(5000);

    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind() failed");
        exit(1);
    }

    if (listen(server_sock, 5) == -1) {
        perror("listen() failed");
        exit(1);
    }

    while (1) {
        socklen_t client_addr_len = sizeof(client_addr);
        client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_sock == -1) {
            perror("accept() failed");
            exit(1);
        }

        pthread_t tid;
        pthread_create(&tid, NULL, client_thread, (void *)client_sock);
        pthread_detach(tid);
    }

    close(server_sock);
    return 0;
}