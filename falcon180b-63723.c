//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define BUFFER_SIZE 1024
#define SERVER_PORT 8080
#define NUM_THREADS 5

int sock;
struct sockaddr_in server_addr;

void *thread_func(void *param);

int main() {
    int i;
    pthread_t threads[NUM_THREADS];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if(sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    for(i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *)i);
    }

    for(i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    close(sock);
    return 0;
}

void *thread_func(void *param) {
    int thread_id = (int)param;
    char buffer[BUFFER_SIZE];

    sprintf(buffer, "Thread %d connected\n", thread_id);
    send(sock, buffer, strlen(buffer), 0);

    char response[BUFFER_SIZE];
    memset(response, 0, sizeof(response));

    while(1) {
        int bytes_received = recv(sock, response, BUFFER_SIZE, 0);
        if(bytes_received <= 0) {
            break;
        }

        printf("Thread %d received message: %s\n", thread_id, response);

        char message[BUFFER_SIZE];
        sprintf(message, "Thread %d acknowledges receipt of message\n", thread_id);
        send(sock, message, strlen(message), 0);
    }

    printf("Thread %d disconnected\n", thread_id);
}