//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_VOTES 100

int sock;
struct sockaddr_in server_addr;
struct sockaddr_in client_addr;
int client_sock[MAX_CLIENTS];
int client_count = 0;
int vote_count = 0;

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *handle_client(void *arg) {
    int client_sock = *(int *) arg;

    char buffer[1024];
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        int bytes_received = recv(client_sock, buffer, sizeof(buffer), 0);

        if (bytes_received <= 0) {
            break;
        }

        printf("Client %d voted for %s\n", client_sock, buffer);

        pthread_mutex_lock(&lock);
        vote_count++;
        pthread_mutex_unlock(&lock);
    }

    close(client_sock);
    return NULL;
}

int main() {
    sock = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(sock, (struct sockaddr *) &server_addr, sizeof(server_addr));

    listen(sock, MAX_CLIENTS);

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        client_count++;
        client_sock[client_count] = accept(sock, (struct sockaddr *) &client_addr, sizeof(client_addr));

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void *) &client_sock[client_count]);
    }

    return 0;
}