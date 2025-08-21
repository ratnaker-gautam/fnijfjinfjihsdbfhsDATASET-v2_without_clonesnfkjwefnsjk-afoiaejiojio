//Falcon-180B DATASET v1.0 Category: Email Client ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

#define MAX 1024
#define PORT 8080
#define SERVER "localhost"

int sock;
struct sockaddr_in server_addr;
char buffer[MAX];

void *receive_message(void *arg) {
    while(1) {
        memset(buffer, 0, MAX);
        if(recv(sock, buffer, MAX, 0) <= 0) {
            printf("Connection closed by server\n");
            exit(0);
        }
        printf("%s", buffer);
    }
    return NULL;
}

int main() {
    pthread_t thread_id;
    int opt = 1;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if(sock == -1) {
        printf("Socket creation failed\n");
        exit(0);
    }

    if(setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        printf("setsockopt() failed\n");
        exit(0);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);

    if(connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Connection failed\n");
        exit(0);
    }

    pthread_create(&thread_id, NULL, receive_message, NULL);

    while(1) {
        fgets(buffer, MAX, stdin);
        send(sock, buffer, strlen(buffer), 0);
    }

    return 0;
}