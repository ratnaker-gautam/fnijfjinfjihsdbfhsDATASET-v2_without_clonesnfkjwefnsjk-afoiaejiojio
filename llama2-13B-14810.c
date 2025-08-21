//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct player {
    char name[50];
    int score;
};

int main(void) {
    int sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    int valread, valwritten;
    char buffer[256];
    struct player players[5];

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 5) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    // Accept an incoming connection
    client_len = sizeof(client);
    client.sin_family = AF_INET;
    client.sin_addr.s_addr = INADDR_ANY;
    client.sin_port = htons(PORT);

    sock = accept(sock, (struct sockaddr *)&client, &client_len);
    if (sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    printf("Connection accepted from client...\n");

    // Read data from the client
    valread = read(sock, buffer, 256);
    if (valread < 0) {
        perror("read failed");
        exit(EXIT_FAILURE);
    }

    printf("Received message from client: %s\n", buffer);

    // Parse the message and update the player scores
    char *name = strtok(buffer, " ");
    int score = atoi(strtok(NULL, " "));
    for (int i = 0; i < 5; i++) {
        if (strcmp(players[i].name, name) == 0) {
            players[i].score = score;
            break;
        }
    }

    // Send the updated scores back to the client
    char *message = "Score updated! Here are the new scores:\n";
    for (int i = 0; i < 5; i++) {
        printf("%d. %s (%d)\n", i + 1, players[i].name, players[i].score);
        strcat(message, players[i].name);
        strcat(message, " (");
        strcat(message, players[i].score);
        strcat(message, ") \n");
    }

    valwritten = write(sock, message, strlen(message));
    if (valwritten < 0) {
        perror("write failed");
        exit(EXIT_FAILURE);
    }

    printf("Sent updated scores to client...\n");

    // Close the socket
    close(sock);

    return 0;
}