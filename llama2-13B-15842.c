//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

#define MAX_CONNECTIONS 1024
#define MAX_PACKET_SIZE 1024

struct connection {
    int sock;
    struct sockaddr_in client_addr;
    char client_name[100];
};

int main() {
    int listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in listen_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(listen_sock, (struct sockaddr *)&listen_addr, sizeof(listen_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening for incoming connections...\n");

    while (1) {
        int client_sock = accept(listen_sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        getpeername(client_sock, (struct sockaddr *)&client_addr, &client_addr_len);

        char client_name[100];
        if (getnameinfo((struct sockaddr *)&client_addr, client_addr_len, client_name, sizeof(client_name), NULL, 0, NULL) != 0) {
            perror("getnameinfo failed");
            exit(EXIT_FAILURE);
        }

        printf("Connection from %s\n", client_name);

        // Here's the twist: instead of simply allowing or denying the connection,
        // we'll make the client solve a simple math puzzle to prove they're human.
        // If they fail, we'll close the connection.

        // Generate a random math puzzle and display it to the client.
        int puzzle = rand() % 100;
        char puzzle_str[100];
        snprintf(puzzle_str, sizeof(puzzle_str), "The answer to the ultimate question of life, the universe, and everything is %d. Prove it!", puzzle);

        if (send(client_sock, puzzle_str, strlen(puzzle_str), 0) < 0) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }

        // Wait for the client to send their answer.
        char answer[100];
        if (recv(client_sock, answer, sizeof(answer), 0) < 0) {
            perror("recv failed");
            exit(EXIT_FAILURE);
        }

        // Check if the client's answer is correct.
        int correct = 0;
        if (puzzle == atoi(answer)) {
            correct = 1;
        }

        // If the client's answer is incorrect, close the connection.
        if (!correct) {
            close(client_sock);
            printf("Connection closed due to incorrect answer\n");
            continue;
        }

        // If the client's answer is correct, allow the connection.
        printf("Connection allowed\n");
        continue;
    }

    return 0;
}