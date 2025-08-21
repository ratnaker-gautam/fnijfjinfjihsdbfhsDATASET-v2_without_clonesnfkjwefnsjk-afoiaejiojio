//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct user {
    char name[20];
    char message[100];
};

int main() {
    int sock, client_sock;
    struct sockaddr_in server, client;
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }
    printf("Server listening on port %d...\n", PORT);
    while (1) {
        client_sock = accept(sock, (struct sockaddr *)&client, (socklen_t*)&client.sin_addr);
        if (client_sock < 0) {
            perror("accept failed");
            exit(1);
        }
        printf("New client connected from IP address %s\n", inet_ntoa(client.sin_addr));
        char buffer[100];
        read(client_sock, buffer, 100);
        printf("Client message: %s\n", buffer);
        struct user *user = (struct user *)malloc(sizeof(struct user));
        strcpy(user->name, "Guest");
        strcpy(user->message, buffer);
        printf("Server message: %s\n", user->message);
        send(client_sock, user->message, strlen(user->message), 0);
        free(user);
        close(client_sock);
    }
    close(sock);
    return 0;
}