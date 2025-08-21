//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BINGO_SIZE 5

void generate_bingo_card(int card[BINGO_SIZE][BINGO_SIZE]) {
    int nums[75] = {0};
    for (int i = 0; i < 75; i++) nums[i] = i + 1;
    srand(time(0));
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            int index;
            do {
                index = rand() % 75;
            } while (nums[index] == 0);
            card[i][j] = nums[index];
            nums[index] = 0; // Mark the number as used
        }
    }
    card[2][2] = 0; // Free space in the center
}

void send_card(int new_socket) {
    int card[BINGO_SIZE][BINGO_SIZE];
    generate_bingo_card(card);
    send(new_socket, card, sizeof(card), 0);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Setsockopt failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Bingo Server is running...\n");

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }
        printf("Client connected, sending Bingo card.\n");
        send_card(new_socket);
        close(new_socket);
    }
    return 0;
}