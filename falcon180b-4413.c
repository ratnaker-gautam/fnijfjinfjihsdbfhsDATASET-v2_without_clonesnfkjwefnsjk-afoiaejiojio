//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/time.h>
#include <pthread.h>
#include <semaphore.h>

#define BUFFER_SIZE 1024
#define MAX_CLIENTS 10
#define MAX_NAME_LENGTH 32
#define MAX_IP_LENGTH 16

struct client {
    char name[MAX_NAME_LENGTH];
    int sock;
};

struct client clients[MAX_CLIENTS];
int num_clients = 0;

sem_t mutex;

void *listen_thread(void *arg) {
    int sock = *(int *)arg;

    char buffer[BUFFER_SIZE];
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(sock, buffer, BUFFER_SIZE, 0);

        if (bytes_received <= 0) {
            close(sock);
            sem_post(&mutex);
            return NULL;
        }

        char *message = strtok(buffer, " ");
        if (message == NULL) {
            continue;
        }

        if (strcmp(message, "NAME") == 0) {
            char name[MAX_NAME_LENGTH];
            strcpy(name, strtok(NULL, " "));
            strncpy(clients[num_clients].name, name, MAX_NAME_LENGTH);
            clients[num_clients].sock = sock;
            num_clients++;
            break;
        }
    }

    sem_post(&mutex);
    return NULL;
}

void *broadcast_thread(void *arg) {
    char message[BUFFER_SIZE];
    while (1) {
        sem_wait(&mutex);

        for (int i = 0; i < num_clients; i++) {
            if (clients[i].sock!= -1) {
                snprintf(message, BUFFER_SIZE, "MESSAGE %s", clients[i].name);
                send(clients[i].sock, message, strlen(message), 0);
            }
        }

        sem_post(&mutex);
        sleep(1);
    }

    return NULL;
}

int main() {
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(12345);
    inet_pton(AF_INET, "0.0.0.0", &server_addr.sin_addr);

    bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(server_sock, 10);

    sem_init(&mutex, 0, 1);

    pthread_t listen_thread_id, broadcast_thread_id;

    pthread_create(&listen_thread_id, NULL, listen_thread, (void *)&server_sock);
    pthread_create(&broadcast_thread_id, NULL, broadcast_thread, NULL);

    pthread_join(listen_thread_id, NULL);
    pthread_join(broadcast_thread_id, NULL);

    close(server_sock);

    return 0;
}