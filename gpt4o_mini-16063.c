//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <time.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024
#define BACKGROUND "\033[48;5;16m"
#define FOREGROUND "\033[38;5;82m"
#define RESET "\033[0m"
#define SLEEP_DURATION 100000

void *receiveData(void *socket_desc) {
    int sock = *(int *)socket_desc;
    char buffer[BUFFER_SIZE];

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        if (recv(sock, buffer, BUFFER_SIZE - 1, 0) <= 0) {
            printf(FOREGROUND "Disconnected from the data hub. Retrying...\n" RESET);
            break;
        }
        printf(FOREGROUND "Received Data: %s\n" RESET, buffer);
    }

    close(sock);
    return NULL;
}

void connectToHub(const char *ip_address) {
    int sock;
    struct sockaddr_in server;
    pthread_t recv_thread;

    // Create a socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(SERVER_PORT);

    // Convert IP address from text to binary form
    if (inet_pton(AF_INET, ip_address, &server.sin_addr) <= 0) {
        perror("Invalid address");
        return;
    }

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connection to data hub failed");
        close(sock);
        return;
    }

    printf(FOREGROUND "Connected to the Cybernetic Data Hub at %s:%d\n" RESET, ip_address, SERVER_PORT);
    
    // Create a thread to handle incoming data
    if (pthread_create(&recv_thread, NULL, receiveData, (void *)&sock) != 0) {
        perror("Failed to create thread");
        close(sock);
        return;
    }

    // Loop for sending requests
    char request[BUFFER_SIZE];
    while (1) {
        printf(FOREGROUND "Enter your request ('exit' to quit): " RESET);
        fgets(request, sizeof(request), stdin);
        request[strcspn(request, "\n")] = 0; // Remove newline

        if (strcmp(request, "exit") == 0) {
            break; // Exit the loop
        }

        if (send(sock, request, strlen(request), 0) == -1) {
            perror("Failed to send request");
        }

        usleep(SLEEP_DURATION); // Simulating delay
    }

    close(sock);
    pthread_join(recv_thread, NULL);
    printf(FOREGROUND "Disconnected from the Cybernetic Data Hub.\n" RESET);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP Address>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *ip_address = argv[1];
    connectToHub(ip_address);

    return EXIT_SUCCESS;
}