//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: Sherlock Holmes
// Sherlock_Holmes_Server.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 256

void deduct_and_response(const char* clue, char* response) {
    if (strstr(clue, "murder") != NULL) {
        strcpy(response, "A murder, you say? Let's investigate the crime scene, shall we?");
    } else if (strstr(clue, "theft") != NULL) {
        strcpy(response, "A theft! The missing item must be of great value.");
    } else {
        strcpy(response, "Hmm... quite puzzling. More information is needed.");
    }
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    char response[BUFFER_SIZE] = {0};

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Sherlock Holmes is now listening for clues...\n");

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        read(new_socket, buffer, BUFFER_SIZE);
        printf("Received clue from Watson: %s\n", buffer);

        deduct_and_response(buffer, response);
        send(new_socket, response, strlen(response), 0);
        printf("Holmes has responded: %s\n", response);

        close(new_socket);
    }

    return 0;
}