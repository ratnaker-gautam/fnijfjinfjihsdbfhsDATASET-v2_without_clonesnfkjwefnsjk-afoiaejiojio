//Falcon2-11B DATASET v1.0 Category: Building a IMAP Client ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <pthread.h>

#define PORT 993
#define MAX_SIZE 1024

struct client_data {
    char username[100];
    char password[100];
    int socket;
    int connected;
};

void* imap_client(void* data) {
    struct client_data* client = (struct client_data*)data;
    char command[MAX_SIZE];
    char response[MAX_SIZE];
    int ret;

    printf("Connecting to IMAP server...\n");
    if ((client->socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    if (connect(client->socket, (struct sockaddr*)&(client->username), sizeof(client->username)) == -1) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    printf("Connected to IMAP server.\n");

    while (1) {
        printf("Enter command: ");
        fgets(command, MAX_SIZE, stdin);
        ret = send(client->socket, command, strlen(command), 0);
        if (ret < 0) {
            perror("send");
            exit(EXIT_FAILURE);
        }

        ret = recv(client->socket, response, MAX_SIZE, 0);
        if (ret < 0) {
            perror("recv");
            exit(EXIT_FAILURE);
        }

        printf("Server response: %s\n", response);

        if (strcmp(response, "Bye") == 0) {
            break;
        }
    }

    printf("Disconnecting from IMAP server...\n");
    if (close(client->socket) == -1) {
        perror("close");
        exit(EXIT_FAILURE);
    }

    printf("Disconnected from IMAP server.\n");
    return NULL;
}

int main() {
    struct client_data client;
    pthread_t thread;

    memset(&client, 0, sizeof(client));
    strcpy(client.username, "user@example.com");
    strcpy(client.password, "password");

    if ((client.socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    if (connect(client.socket, (struct sockaddr*)&(client.username), sizeof(client.username)) == -1) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    if (pthread_create(&thread, NULL, imap_client, &client) == -1) {
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }

    pthread_join(thread, NULL);

    return 0;
}