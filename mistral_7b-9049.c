//MISTRAL-7B DATASET v1.0 Category: Networking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argC, char *argV[]) {
    int sock = 0, new_sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE] = {0};
    char send_buffer[100] = {0};
    char *hello = "Hello, Server!";

    if (argC != 2) {
        printf("Usage: %s <IP Address>\n", argV[0]);
        return -1;
    }

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation error");
        return -1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, argV[1], &serv_addr.sin_addr) <= 0) {
        perror("invalid address / address not supported");
        return -1;
    }

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connection failed");
        return -1;
    }

    send(sock, hello, strlen(hello), 0);
    printf("Hello sent to server!\n");

    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("Server replied: %s\n", buffer);

    if ((new_sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation error");
        return -1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(54000);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(new_sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        return -1;
    }

    listen(new_sock, 3);
    printf("Waiting for incoming connection...\n");

    if ((new_sock = accept(new_sock, NULL, NULL)) < 0) {
        perror("accept");
        return -1;
    }

    printf("Connection accepted!\n");

    strcpy(send_buffer, "Received message from server!");
    send(new_sock, send_buffer, strlen(send_buffer), 0);

    close(new_sock);
    close(sock);

    return 0;
}