//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock1, sock2;
    struct sockaddr_in server, client;
    socklen_t clilen;
    char buffer[256];
    char player1_move, player2_move;

    // Create the socket
    sock1 = socket(AF_INET, SOCK_STREAM, 0);
    if (sock1 < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(sock1, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock1, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    // Accept an incoming connection
    clilen = sizeof(client);
    sock2 = accept(sock1, (struct sockaddr *)&client, &clilen);
    if (sock2 < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    printf("Connection accepted from client IP address %s port %d...\n",
           inet_ntoa(client.sin_addr), ntohs(client.sin_port));

    // Game loop
    while (1) {
        // Read the move from player 1
        printf("Player 1, enter your move (rock, paper, or scissors): ");
        fgets(buffer, 255, stdin);
        player1_move = buffer[0];

        // Read the move from player 2
        printf("Player 2, enter your move (rock, paper, or scissors): ");
        fgets(buffer, 255, stdin);
        player2_move = buffer[0];

        // Check the moves and determine the winner
        if (player1_move == 'r' && player2_move == 'r') {
            printf("Tie! Both players chose rock.\n");
        } else if (player1_move == 'r' && player2_move == 'p') {
            printf("Player 1 wins! Rock beats paper.\n");
        } else if (player1_move == 'r' && player2_move == 's') {
            printf("Player 2 wins! Scissors beats rock.\n");
        } else if (player1_move == 'p' && player2_move == 'r') {
            printf("Player 2 wins! Paper beats rock.\n");
        } else if (player1_move == 'p' && player2_move == 's') {
            printf("Tie! Both players chose paper.\n");
        } else if (player1_move == 's' && player2_move == 'r') {
            printf("Player 1 wins! Scissors beats rock.\n");
        } else if (player1_move == 's' && player2_move == 'p') {
            printf("Player 2 wins! Scissors beats paper.\n");
        }

        // Send the move back to the other player
        send(sock2, &player1_move, 1, 0);
    }

    // Close the sockets
    close(sock1);
    close(sock2);

    return 0;
}