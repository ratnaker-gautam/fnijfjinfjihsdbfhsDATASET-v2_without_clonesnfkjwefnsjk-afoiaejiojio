//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Inspired by the "Conway's Game of Life" cellular automaton

// Define the board size
#define WIDTH 80
#define HEIGHT 25

// Define the cell states
#define DEAD 0
#define ALIVE 1

// Define the neighborhood
#define NEIGHBORS 8

// Define the game rules
#define BIRTH_RULE 3
#define SURVIVAL_RULE 2

// Create the game board
int board[WIDTH][HEIGHT];

// Initialize the game board
void init_board() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            board[i][j] = DEAD;
        }
    }
}

// Print the game board
void print_board() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%c", board[i][j] ? 'X' : ' ');
        }
        printf("\n");
    }
}

// Update the game board
void update_board() {
    int neighbor_count[WIDTH][HEIGHT];

    // Count the number of neighbors for each cell
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            neighbor_count[i][j] = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 && l == 0) {
                        continue;
                    }

                    int x = (i + k + WIDTH) % WIDTH;
                    int y = (j + l + HEIGHT) % HEIGHT;

                    neighbor_count[i][j] += board[x][y];
                }
            }
        }
    }

    // Update the cell states
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (board[i][j] == DEAD && neighbor_count[i][j] == BIRTH_RULE) {
                board[i][j] = ALIVE;
            } else if (board[i][j] == ALIVE && (neighbor_count[i][j] < SURVIVAL_RULE || neighbor_count[i][j] > NEIGHBORS)) {
                board[i][j] = DEAD;
            }
        }
    }
}

// Main game loop
int main() {
    // Initialize the game board
    init_board();

    // Set up the TCP server
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(1234);

    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(1);
    }

    // Accept client connections
    int connfd;
    while ((connfd = accept(sockfd, NULL, NULL)) > 0) {
        // Send the initial game board to the client
        char buf[WIDTH * HEIGHT + 1];
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                buf[i * HEIGHT + j] = board[i][j] ? 'X' : ' ';
            }
        }
        buf[WIDTH * HEIGHT] = '\0';
        send(connfd, buf, strlen(buf), 0);

        // Run the game loop
        while (1) {
            // Update the game board
            update_board();

            // Send the updated game board to the client
            for (int i = 0; i < WIDTH; i++) {
                for (int j = 0; j < HEIGHT; j++) {
                    buf[i * HEIGHT + j] = board[i][j] ? 'X' : ' ';
                }
            }
            buf[WIDTH * HEIGHT] = '\0';
            send(connfd, buf, strlen(buf), 0);

            // Sleep for a while
            usleep(100000);
        }

        // Close the client connection
        close(connfd);
    }

    // Close the server socket
    close(sockfd);

    return 0;
}