//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define BUF_SIZE 1024
#define PORT 8080

int sock;
struct sockaddr_in server_addr;
char *server_ip = "speedtest.net";

void *thread_func(void *arg) {
    int bytes_received;
    char buffer[BUF_SIZE];
    while (1) {
        bytes_received = recv(sock, buffer, BUF_SIZE, 0);
        if (bytes_received <= 0) {
            break;
        }
        printf("%s", buffer);
    }
    return NULL;
}

int main() {
    pthread_t thread_id;
    int thread_return;
    int ret;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, server_ip, &server_addr.sin_addr);

    ret = connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (ret < 0) {
        printf("Error connecting to server\n");
        return 1;
    }

    printf("Connected to server\n");

    pthread_create(&thread_id, NULL, thread_func, NULL);

    while (1) {
        char buffer[BUF_SIZE];
        sprintf(buffer, "GET / HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n", server_ip);
        send(sock, buffer, strlen(buffer), 0);
        sleep(1);
    }

    close(sock);
    return 0;
}