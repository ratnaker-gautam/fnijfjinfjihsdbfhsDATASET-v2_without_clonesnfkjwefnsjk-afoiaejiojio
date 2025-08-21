//Falcon2-11B DATASET v1.0 Category: Building a IMAP Client ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_PORT 143

int main() {
    int server_socket, new_socket;
    int status;
    struct sockaddr_in server_address;
    char buffer[1024];
    char* server_address_string = "127.0.0.1";

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    bzero(&server_address, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = inet_addr(server_address_string);
    server_address.sin_port = htons(SERVER_PORT);

    status = connect(server_socket, (struct sockaddr*)&server_address, sizeof(server_address));
    if (status < 0) {
        printf("Connection failed\n");
        return 1;
    }

    printf("Connected to server\n");

    while (1) {
        printf("Enter command: ");
        fgets(buffer, sizeof(buffer), stdin);
        if (send(server_socket, buffer, strlen(buffer), 0) < 0) {
            printf("Send failed\n");
            break;
        }
        bzero(buffer, sizeof(buffer));
        if (recv(server_socket, buffer, sizeof(buffer), 0) < 0) {
            printf("Receive failed\n");
            break;
        }
        printf("%s", buffer);
    }

    close(server_socket);
    return 0;
}