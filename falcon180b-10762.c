//Falcon-180B DATASET v1.0 Category: Email Client ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_SIZE 1000
#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"

void send_message(int sock, char *message) {
    send(sock, message, strlen(message), 0);
}

void receive_message(int sock, char *buffer) {
    bzero(buffer, MAX_SIZE);
    recv(sock, buffer, MAX_SIZE, 0);
    printf("Message received: %s", buffer);
}

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char message[MAX_SIZE];
    char buffer[MAX_SIZE];

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    printf("Connected to server.\n");

    while(1) {
        printf("Enter your message: ");
        fgets(message, MAX_SIZE, stdin);

        if(strcmp(message, "quit") == 0) {
            send_message(sock, message);
            break;
        }

        send_message(sock, message);
        receive_message(sock, buffer);
    }

    close(sock);
    return 0;
}