//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define BUFFER_SIZE 1024

struct sockaddr_in server_addr;
int sock;
char buffer[BUFFER_SIZE];

void *receive_data(void *arg) {
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(sock, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            printf("Connection closed by server.\n");
            break;
        }
        printf("Received message: %s\n", buffer);
    }
    return NULL;
}

void send_data(char *message) {
    send(sock, message, strlen(message), 0);
}

int main() {
    int port = 8080;
    char ip[16] = "127.0.0.1";

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket.\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(ip);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server.\n");
        exit(1);
    }

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, receive_data, NULL);

    while (1) {
        char input[BUFFER_SIZE];
        printf("Enter message to send: ");
        fgets(input, BUFFER_SIZE, stdin);
        send_data(input);
    }

    close(sock);
    return 0;
}