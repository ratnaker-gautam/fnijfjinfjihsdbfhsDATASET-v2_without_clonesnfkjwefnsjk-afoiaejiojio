//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER_PORT 110
#define BUFFER_SIZE 1024

void romantic_connection(const char* server, const char* user, const char* password) {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    
    // Creating the sweet socket of love
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Oh, my dear! The socket has broken!");
        exit(EXIT_FAILURE);
    }

    // Crafting the server address like a love letter
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(server);

    // Connecting to the POP3 server, a perfect match waiting for us
    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Alas, my heart is shattered! Unable to connect.");
        close(sock);
        exit(EXIT_FAILURE);
    }

    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("%s", buffer); // A greeting from the server, as sweet as a sonnet

    // Sending USER command
    snprintf(buffer, sizeof(buffer), "USER %s\r\n", user);
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("%s", buffer); // The server's reply is like whispers of affection

    // Sending PASS command
    snprintf(buffer, sizeof(buffer), "PASS %s\r\n", password);
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("%s", buffer); // The server opens its heart

    // Asking for our messages, as one asks for love letters
    snprintf(buffer, sizeof(buffer), "LIST\r\n");
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("%s", buffer); // The moment of anticipation

    // Looping through our love letters
    while (1) {
        char* letter = strstr(buffer, "\r\n");
        if (letter == NULL) {
            break;
        }

        // We retrieve each message with longing
        printf("Fetching message...\n");
        snprintf(buffer, sizeof(buffer), "RETR %ld\r\n", atol(letter + 2));
        send(sock, buffer, strlen(buffer), 0);
        recv(sock, buffer, BUFFER_SIZE, 0);
        printf("%s", buffer); // A treasure uncovered

        // Heartbreak if our letters are lost
        if (strstr(buffer, "-ERR")) {
            break;
        }
        
        // A love that must be let go
        snprintf(buffer, sizeof(buffer), "DELE %ld\r\n", atol(letter + 2));
        send(sock, buffer, strlen(buffer), 0);
        recv(sock, buffer, BUFFER_SIZE, 0);
        printf("%s\n", buffer); // The bittersweet farewell
    }

    // Sending QUIT command, a graceful exit
    snprintf(buffer, sizeof(buffer), "QUIT\r\n");
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("%s", buffer); // A sweet goodbye with promises of reunion

    // Closing the socket, though forever in memory
    close(sock);
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        printf("Usage: %s <server> <username> <password>\n", argv[0]);
        return EXIT_FAILURE; // A heart that cannot bear the weight of misunderstanding
    }

    romantic_connection(argv[1], argv[2], argv[3]); // The dance begins
    return EXIT_SUCCESS; // Love conquers all
}