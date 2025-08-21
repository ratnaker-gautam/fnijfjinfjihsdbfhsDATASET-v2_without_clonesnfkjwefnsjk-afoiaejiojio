//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 256

void *handle_client(void *client_socket);
void surreal_response(char *message, char *response);
void sleep_and_wander(int seconds);

int main() {
    int server_fd, client_socket[MAX_CLIENTS], max_clients = MAX_CLIENTS, activity, valread;
    struct sockaddr_in address;
    int opt = 1, addrlen = sizeof(address);
    char buffer[BUFFER_SIZE];
    
    // The painful birth of the server
    printf("The server awakens...\n");
    
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed in a dream");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Socket options weirdly misaligned");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Binding to the floating point of existence failed");
        exit(EXIT_FAILURE);
    }
    
    if (listen(server_fd, max_clients) < 0) {
        perror("Listening to the echoes of eternity failed");
        exit(EXIT_FAILURE);
    }

    printf("The server breathes softly, waiting...\n");
    
    while (1) {
        sleep_and_wander(2);
        if ((client_socket[0] = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen))) {
            pthread_t tid;
            printf("A new connection born from the ether...\n");
            if (pthread_create(&tid, NULL, handle_client, &client_socket[0]) != 0) {
                perror("Thread creation failed in the labyrinth of dreams");
                exit(EXIT_FAILURE);
            }
            pthread_detach(tid);
        }
    }
    return 0;
}

void *handle_client(void *param) {
    int sock = *(int *)param;
    char buffer[BUFFER_SIZE] = {0};
    char response[BUFFER_SIZE];

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int valread = read(sock, buffer, BUFFER_SIZE);
        if (valread <= 0) {
            printf("A whisper faded into the void...\n");
            close(sock);
            return NULL;
        }
        
        printf("Received a message from another realm: %s\n", buffer);
        surreal_response(buffer, response);
        send(sock, response, strlen(response), 0);
        printf("Sent a response into the cosmos: %s\n", response);
        sleep_and_wander(1);
    }
}

void surreal_response(char *message, char *response) {
    char *responses[] = {
        "The stars align as chaos finds form.",
        "A fish swims through the sky of yesterday.",
        "Time is a puddle reflecting your thoughts.",
        "The clouds weep lemonade for every lost dream.",
        "A paradox walks through the door, wearing a hat.",
        "The echo of your words dances on the waves of silence."
    };
    
    int random_index = rand() % (sizeof(responses) / sizeof(char *));
    snprintf(response, BUFFER_SIZE, "%s", responses[random_index]);
}

void sleep_and_wander(int seconds) {
    struct timespec ts;
    ts.tv_sec = seconds;
    ts.tv_nsec = 0;
    nanosleep(&ts, NULL);
}