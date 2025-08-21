//Falcon-180B DATASET v1.0 Category: Table Game ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define BUFFER_SIZE 1024
#define NUM_THREADS 10
#define PORT 8080

typedef struct {
    int sock;
    char name[20];
} client_t;

client_t clients[NUM_THREADS];
pthread_t threads[NUM_THREADS];
int thread_count = 0;

void *handle_client(void *arg) {
    client_t *client = (client_t *) arg;
    char buffer[BUFFER_SIZE];
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client->sock, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            break;
        }
        printf("%s: %s\n", client->name, buffer);
        send(client->sock, buffer, strlen(buffer), 0);
    }
    close(client->sock);
    return NULL;
}

int main() {
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    bind(server_sock, (struct sockaddr *) &server_addr, sizeof(server_addr));
    listen(server_sock, NUM_THREADS);

    while (1) {
        printf("Waiting for client...\n");
        socklen_t addr_size = sizeof(server_addr);
        int client_sock = accept(server_sock, (struct sockaddr *) &server_addr, &addr_size);
        char name[20];
        sprintf(name, "Client %d", thread_count++);
        strcpy(clients[thread_count - 1].name, name);
        clients[thread_count - 1].sock = client_sock;
        pthread_create(&threads[thread_count - 1], NULL, handle_client, &clients[thread_count - 1]);
        printf("%s connected.\n", name);
    }

    return 0;
}