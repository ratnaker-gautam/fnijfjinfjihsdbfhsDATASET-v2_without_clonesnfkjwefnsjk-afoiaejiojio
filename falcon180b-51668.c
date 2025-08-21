//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT "8080"
#define SERVER_IP "127.0.0.1"

typedef struct {
    int sock;
    struct sockaddr_in server_addr;
} client_info;

void *handle_client(void *arg) {
    client_info *client = arg;
    char buffer[1024];
    int len;
    while ((len = recv(client->sock, buffer, sizeof(buffer), 0)) > 0) {
        buffer[len] = '\0';
        printf("Received message: %s\n", buffer);
    }
    close(client->sock);
    free(client);
}

int main() {
    int sock, newsock, val;
    struct sockaddr_in server_addr, client_addr;
    int addrlen;
    char buffer[1024];
    client_info *client;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(atoi(PORT));
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        exit(1);
    }

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        fgets(buffer, sizeof(buffer), stdin);
        send(sock, buffer, strlen(buffer), 0);
    }

    close(sock);
    return 0;
}