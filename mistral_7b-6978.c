//MISTRAL-7B DATASET v1.0 Category: Networking ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sock = 0, new_sock = 0;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    char *hello = "Hello from server";

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("\nSocket creation error\n");
        return -1;
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(sock, (struct sockaddr *)&address, sizeof(address)) < 0) {
        printf("\nBind failed\n");
        return -1;
    }
    if (listen(sock, 3) < 0) {
        printf("\nListen\n");
        return -1;
    }

    printf("\nWaiting for incoming connection...\n");
    if ((new_sock = accept(sock, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        printf("\nAccept error \n");
        return -1;
    }

    printf("\nConnection accepted\n");
    send(new_sock, hello, strlen(hello), 0);
    printf("\nHello message sent\n");

    recv(new_sock, buffer, BUFFER_SIZE, 0);
    printf("\nClient message received: %s\n", buffer);

    close(new_sock);
    close(sock);

    return 0;
}