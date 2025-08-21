//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX 100
#define PORT 8080
#define SERVER_IP "127.0.0.1"

int sock;
struct sockaddr_in server;
pthread_t thread_id;
char message[MAX];
int message_len;

void *thread_func(void *arg) {
    while (1) {
        sleep(1);
        printf("Sending message to server...\n");
        send(sock, message, message_len, 0);
    }
    return NULL;
}

int main() {
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr(SERVER_IP);

    connect(sock, (struct sockaddr *)&server, sizeof(server));

    while (1) {
        memset(message, 0, MAX);
        fgets(message, MAX, stdin);
        message_len = strlen(message);

        pthread_create(&thread_id, NULL, thread_func, NULL);
    }

    close(sock);
    return 0;
}