//LLAMA2-13B DATASET v1.0 Category: Recursive ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>

#define MAX_CLIENT_CONNECTIONS 10
#define MAX_MESSAGE_LENGTH 1024

struct client_data {
    int sock;
    char *message;
};

void recv_client(int sock) {
    char buffer[MAX_MESSAGE_LENGTH];
    int len = recv(sock, buffer, MAX_MESSAGE_LENGTH, 0);
    if (len > 0) {
        printf("Client %d: %s\n", sock, buffer);
        if (strcmp(buffer, "QUIT") == 0) {
            close(sock);
        } else {
            char *message = malloc(len + 1);
            strcpy(message, buffer);
            message[len] = '\0';
            recv_client_async(sock, message);
        }
    }
}

void recv_client_async(int sock, char *message) {
    if (strcmp(message, "QUIT") == 0) {
        close(sock);
    } else {
        int child_pid = fork();
        if (child_pid == 0) {
            // Child process
            char *new_message = malloc(strlen(message) + 1);
            strcpy(new_message, message);
            new_message[strlen(message)] = '\0';
            recv_client_async(sock, new_message);
        } else {
            // Parent process
            wait(NULL);
        }
    }
}

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = INADDR_ANY
    };
    bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(sock, MAX_CLIENT_CONNECTIONS);

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        struct client_data *client_data = malloc(sizeof(struct client_data));
        client_data->sock = client_sock;
        recv_client(client_sock);
        free(client_data);
    }

    return 0;
}