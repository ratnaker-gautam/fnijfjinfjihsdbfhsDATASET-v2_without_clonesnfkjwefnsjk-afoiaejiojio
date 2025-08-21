//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define TRUE 1
#define FALSE 0
#define NUM_BAGS 1000

typedef struct {
    int id;
    int destination;
    int status;
    int location;
} Bag;

Bag bags[NUM_BAGS];
int num_bags = 0;

pthread_mutex_t bag_mutex = PTHREAD_MUTEX_INITIALIZER;

void *handle_bag(void *arg) {
    int bag_id = *(int *) arg;
    int i;

    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].id == bag_id) {
            bags[i].status = 1;
            break;
        }
    }
}

int main() {
    int server_socket, new_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = TRUE;
    int addrlen = sizeof(client_addr);

    num_bags = 0;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, (char *) &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(1234);

    if (bind(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (TRUE) {
        new_socket = accept(server_socket, (struct sockaddr *) &client_addr, (socklen_t *) &addrlen);

        if (new_socket < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_bag, (void *) &new_socket);
    }

    return 0;
}