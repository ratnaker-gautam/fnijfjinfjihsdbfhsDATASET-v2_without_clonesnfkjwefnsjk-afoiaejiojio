//Falcon2-11B DATASET v1.0 Category: Appointment Scheduler ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CLIENTS 10

typedef struct {
    int id;
    char name[50];
    struct timeval start_time;
} Client;

int main() {
    Client clients[MAX_CLIENTS];
    int num_clients = 0;

    srand(time(NULL));

    printf("Welcome to the Appointment Scheduler!\n");

    while (num_clients < MAX_CLIENTS) {
        printf("Enter client ID (0-9): ");
        int id;
        scanf("%d", &id);

        if (id < 0 || id >= MAX_CLIENTS) {
            printf("Invalid client ID. Please try again.\n");
            continue;
        }

        Client *client = &clients[id];

        printf("Enter client name: ");
        fgets(client->name, sizeof(client->name), stdin);

        struct timeval current_time;
        gettimeofday(&current_time, NULL);

        client->start_time.tv_sec = current_time.tv_sec;
        client->start_time.tv_usec = current_time.tv_usec;

        printf("Client %d added with ID %d and name %s.\n", num_clients + 1, id, client->name);

        num_clients++;
    }

    for (int i = 0; i < num_clients; i++) {
        Client *client = &clients[i];
        printf("Client %d: %s\n", i + 1, client->name);
    }

    printf("Appointment scheduling complete.\n");

    return 0;
}