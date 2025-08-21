//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: retro
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// A rudimentary ASCII art representation of a classic arcade-style coin-op cabinet
void ShowCabinetArt() {
    printf("\n\n");
    printf("                ____________________________________________\n");
    printf("               /___________________________________________ \\\n");
    printf("              |                                             |\n");
    printf("              |   .-. .-.   .-. .-.   .-. .-.   .-. .-.   |\n");
    printf("              |  ( O| |O ) ( O| |O ) ( O| |O ) ( O| |O )  |\n");
    printf("              |   '-'   '-'   '-'   '-'   '-'   '-'   '-'  |\n");
    printf("              =============================================\n");
    printf("              |          /=================\                  |\n");
    printf("              |         |       .---.       |                 |\n");
    printf("              |         |======|     |======|                 |\n");
    printf("              |         |      |_____|      |                 |\n");
    printf("              |         |=================|                 |\n");
    printf("              |          \\===============/                  |\n");
    printf("              =============================================\n\n");
}

// The main loop of the program, where the player interacts with the game
void StartGame(int sockfd) {
    char buffer[1024];
    int bytes_received;
    int points = 0;

    // Send a welcome message to the player
    strcpy(buffer, "Welcome to the Game! Let's Play!\n");
    send(sockfd, buffer, strlen(buffer), 0);

    // The game loop continues until the player quits or loses all their points
    while (true) {
        // Receive a command from the player
        bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
        if (bytes_received <= 0) {
            break;
        }

        // Parse the command and take appropriate action
        char *command = strtok(buffer, " ");
        if (strcmp(command, "quit") == 0) {
            break;
        } else if (strcmp(command, "play") == 0) {
            // Generate a random number for the player to guess
            int target = rand() % 100 + 1;

            // Send the target number to the player
            sprintf(buffer, "%d\n", target);
            send(sockfd, buffer, strlen(buffer), 0);

            // Receive the player's guess
            bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
            if (bytes_received <= 0) {
                break;
            }

            // Parse the guess and check if it is correct
            int guess = atoi(buffer);
            if (guess == target) {
                // Player guessed correctly, increment their points
                points++;

                // Send a congratulatory message to the player
                strcpy(buffer, "Congratulations! You guessed correctly!\n");
                send(sockfd, buffer, strlen(buffer), 0);
            } else {
                // Player guessed incorrectly, decrement their points
                points--;

                // Send a message to the player indicating they guessed incorrectly
                strcpy(buffer, "Sorry, that is incorrect.\n");
                send(sockfd, buffer, strlen(buffer), 0);
            }
        } else {
            // Invalid command, send an error message to the player
            strcpy(buffer, "Invalid command. Please enter 'play' or 'quit'.\n");
            send(sockfd, buffer, strlen(buffer), 0);
        }

        // Send the player their updated points
        sprintf(buffer, "Your score: %d\n", points);
        send(sockfd, buffer, strlen(buffer), 0);
    }
}

int main() {
    // Initialize the RNG
    srand(time(NULL));

    // Show the ASCII art of the cabinet
    ShowCabinetArt();

    // Create a socket for communication with the client
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to a specific address and port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(12345);
    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Start listening for incoming connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    printf("Waiting for players to join...\n");

    // Accept an incoming connection from a client
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_sockfd = accept(sockfd, (struct sockaddr *) &client_addr, &client_addr_len);
    if (client_sockfd == -1) {
        perror("accept");
        return EXIT_FAILURE;
    }

    // Start the game with the connected client
    StartGame(client_sockfd);

    // Close the client socket
    close(client_sockfd);

    // Close the server socket
    close(sockfd);

    return EXIT_SUCCESS;
}