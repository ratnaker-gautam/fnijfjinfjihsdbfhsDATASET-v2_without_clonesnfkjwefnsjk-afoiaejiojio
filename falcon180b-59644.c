//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define BUF_SIZE 1024
#define PORT 8888
#define IP "127.0.0.1"

int sock;
struct sockaddr_in serv_addr;

void *thread_func(void *arg) {
    char buffer[BUF_SIZE];
    while (1) {
        memset(buffer, 0, BUF_SIZE);
        fgets(buffer, BUF_SIZE, stdin);
        send(sock, buffer, strlen(buffer), 0);
    }
}

int main() {
    pthread_t thread_id;
    char buffer[BUF_SIZE];
    memset(buffer, 0, BUF_SIZE);

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == 0) {
        printf("Error: Cannot create socket\n");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, IP, &serv_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error: Cannot connect to server\n");
        exit(1);
    }

    pthread_create(&thread_id, NULL, thread_func, NULL);

    while (1) {
        memset(buffer, 0, BUF_SIZE);
        fgets(buffer, BUF_SIZE, stdin);
        if (strcmp(buffer, "exit\n") == 0) {
            pthread_cancel(thread_id);
            printf("Exiting...\n");
            close(sock);
            exit(0);
        }
    }

    return 0;
}