//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024
#define SERVER_PORT 143
#define SERVER_ADDRESS "localhost"

int clients[MAX_CLIENTS];
int num_clients = 0;

void *handle_client(void *arg) {
    int client_socket = *(int *) arg;
    char buffer[BUFFER_SIZE];

    printf("Client %d connected.\n", client_socket);

    while(fgets(buffer, BUFFER_SIZE, stdin)!= NULL) {
        if(send(client_socket, buffer, strlen(buffer), 0) == -1) {
            printf("Error sending message to client %d.\n", client_socket);
            break;
        }
    }

    close(client_socket);

    printf("Client %d disconnected.\n", client_socket);

    return NULL;
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(client_addr);
    int opt = 1;

    if(setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1) {
        printf("Error setting socket option.\n");
        return 1;
    }

    if(bind(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket.\n");
        return 1;
    }

    if(listen(server_socket, MAX_CLIENTS) == -1) {
        printf("Error listening on socket.\n");
        return 1;
    }

    printf("IMAP server started on port %d.\n", SERVER_PORT);

    while(1) {
        client_socket = accept(server_socket, (struct sockaddr *) &client_addr, &addrlen);

        if(client_socket == -1) {
            printf("Error accepting connection.\n");
            continue;
        }

        if(num_clients >= MAX_CLIENTS) {
            printf("Maximum number of clients reached.\n");
            close(client_socket);
            continue;
        }

        clients[num_clients] = client_socket;
        num_clients++;

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void *) &client_socket);
    }

    return 0;
}