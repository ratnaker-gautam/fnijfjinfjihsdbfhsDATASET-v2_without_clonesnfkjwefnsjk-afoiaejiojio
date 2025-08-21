//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_PLAYERS 10
#define MAX_GUESSES 10

struct player {
    int id;
    int guesses;
    int correct;
};

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(1234),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    listen(sock, 5);

    struct player players[MAX_PLAYERS];
    int player_count = 0;

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);

        if (client_sock < 0) {
            perror("accept failed");
            exit(1);
        }

        int player_id = player_count % MAX_PLAYERS;
        players[player_id].id = player_count++;
        players[player_id].guesses = 0;
        players[player_id].correct = 0;

        char buffer[1024];
        recv(client_sock, buffer, 1024, 0);
        int guess = atoi(buffer);

        if (guess > 0 && guess < 10) {
            players[player_id].guesses++;
            if (guess == 5) {
                players[player_id].correct++;
            }
        }

        send(client_sock, "Guess again!", 12, 0);

        if (players[player_id].correct == 5) {
            printf("Player %d won! (%d correct guesses)\n", players[player_id].id, players[player_id].correct);
            close(client_sock);
        }
    }

    return 0;
}