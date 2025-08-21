//MISTRAL-7B DATASET v1.0 Category: Networking ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sock, new_sock;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    char *msg = "YOU_HAVE_BEEN_WITNESSED_BY_THE_GHOST_OF_NETWORKING!";

    if((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation error");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if(bind(sock, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if(listen(sock, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Waiting for incoming connection...\n");

    if((new_sock = accept(sock, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    printf("Connection from: %s:%d\n", inet_ntoa(address.sin_addr), ntohs(address.sin_port));

    send(new_sock, msg, strlen(msg), 0);

    printf("Sent message: %s\n", msg);

    close(new_sock);
    close(sock);

    return 0;
}

// ...and here comes the ghost...

int __ghost__() {
    int sock, new_sock;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    char *msg = "THE_NETWORK_IS_MY_PLAYGROUND!";

    if((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation error");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = inet_addr("127.0.0.1");
    address.sin_port = htons(PORT);

    if(connect(sock, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }

    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("%s\n", buffer);

    send(sock, msg, strlen(msg), 0);

    close(sock);
}