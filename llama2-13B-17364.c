//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdbool.h>
#include <sys/wait.h>

#define PORT_RANGE 1024  // range of ports to scan (1024-65535)
#define MAX_PLAYERS 10    // maximum number of players in the game
#define PLAYER_NAME_LEN 20 // length of player names (including null term)

// structure to hold player information
typedef struct {
    int sock;    // socket for communication
    int port;   // port number found open
    char name[PLAYER_NAME_LEN]; // player name
} player_t;

// function to create a socket
int create_socket(void) {
    int sock;
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// function to connect to a target host
void connect_to_host(player_t *player, char *host, int port) {
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, host, &server_addr.sin_addr);
    player->sock = connect(player->sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (player->sock < 0) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }
}

// function to send a packet to a target host
void send_packet(player_t *player, char *data) {
    int sent = send(player->sock, data, strlen(data), 0);
    if (sent < 0) {
        perror("packet sending failed");
        exit(EXIT_FAILURE);
    }
}

// function to receive a packet from a target host
char *receive_packet(player_t *player) {
    char buffer[1024];
    int received = recv(player->sock, buffer, 1024, 0);
    if (received < 0) {
        perror("packet receiving failed");
        exit(EXIT_FAILURE);
    }
    return buffer;
}

// function to scan for open ports on a target host
void scan_ports(player_t *player, char *host) {
    int i;
    for (i = 1; i < PORT_RANGE; i++) {
        char port_str[5];
        snprintf(port_str, sizeof(port_str), "%d", i);
        connect_to_host(player, host, atoi(port_str));
        send_packet(player, "A");
        char *response = receive_packet(player);
        if (response == NULL) {
            continue;
        }
        if (strcmp(response, "B") == 0) {
            player->port = i;
            break;
        }
    }
}

// main game loop
void game_loop(player_t *players, int num_players) {
    int i;
    for (i = 0; i < num_players; i++) {
        player_t *player = players + i;
        scan_ports(player, player->name);
        printf("Player %d: Port %d\n", i, player->port);
    }
}

int main(void) {
    // create a socket
    int sock = create_socket();
    if (sock < 0) {
        exit(EXIT_FAILURE);
    }

    // create a list of players
    player_t *players = malloc(MAX_PLAYERS * sizeof(player_t));
    if (players == NULL) {
        perror("memory allocation failed");
        exit(EXIT_FAILURE);
    }

    // initialize player information
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].sock = sock;
        players[i].port = 0;
        players[i].name[0] = '\0';
    }

    // start the game loop
    game_loop(players, MAX_PLAYERS);

    // close the socket
    close(sock);

    return 0;
}