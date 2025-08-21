//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_SIZE 1024

struct event {
    time_t timestamp;
    char message[MAX_EVENT_SIZE];
};

struct event_queue {
    struct event events[MAX_EVENTS];
    int head;
    int tail;
};

void event_queue_init(struct event_queue *queue) {
    queue->head = 0;
    queue->tail = 0;
}

void event_queue_push(struct event_queue *queue, struct event *event) {
    queue->events[queue->tail] = *event;
    queue->tail = (queue->tail + 1) % MAX_EVENTS;
}

struct event *event_queue_pop(struct event_queue *queue) {
    if (queue->head == queue->tail) {
        return NULL;
    }
    struct event *event = &queue->events[queue->head];
    queue->head = (queue->head + 1) % MAX_EVENTS;
    return event;
}

int main() {
    // Create the event queue
    struct event_queue event_queue;
    event_queue_init(&event_queue);

    // Create the server socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        exit(1);
    }

    // Bind the server socket to the local address
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = htonl(INADDR_ANY);
    server_address.sin_port = htons(12345);
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) == -1) {
        perror("listen");
        exit(1);
    }

    // Accept incoming connections
    while (1) {
        // Accept the incoming connection
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        // Receive the event from the client
        struct event event;
        int bytes_received = recv(client_socket, &event, sizeof(event), 0);
        if (bytes_received == -1) {
            perror("recv");
            close(client_socket);
            continue;
        }

        // Add the event to the event queue
        event_queue_push(&event_queue, &event);

        // Close the client socket
        close(client_socket);
    }

    // Close the server socket
    close(server_socket);

    return 0;
}