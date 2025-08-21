//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define BACK_LOG 5

void sendLoveMessage(int client_socket) {
    const char *heartfeltMessage = 
        "Ah, my dear, the world outside may rage,\n"
        "But within these walls, love is the only sage.\n"
        "I shall guard your heart, like a noble knight,\n"
        "Through firewalls and packets, I'll hold you tight.\n\n";

    send(client_socket, heartfeltMessage, strlen(heartfeltMessage), 0);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];

    // Creating the socket of poetry and protection
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Failed to create socket, oh how my heart aches!");
        exit(EXIT_FAILURE);
    }

    // Setting the enchanting address and port to listen upon
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Binding the heart to the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Oh no, my love is unrequited by this binding!");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Waiting for lovers to connect
    if (listen(server_socket, BACK_LOG) < 0) {
        perror("I cannot bear this silence, let the lovers come!");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Oh sweet silence! Awaiting your arrival on the sweet port %d...\n", PORT);

    while (1) {
        // Accepting the embrace of a new client
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("The heart fainted; I cannot accept you...");
            continue;
        }

        printf("A heart has connected! (IP: %s)\n", inet_ntoa(client_addr.sin_addr));
        
        // Sending a love message through the firewall of the heart
        sendLoveMessage(client_socket);

        // Listening to the love story
        ssize_t valread = read(client_socket, buffer, BUFFER_SIZE);
        if (valread > 0) {
            buffer[valread] = '\0'; // Ensure the string is null-terminated
            printf("A reply from the heart was received: %s\n", buffer);
        } else {
            perror("The whispers have gone silent...");
        }

        // Closing the socket with bittersweet farewell
        close(client_socket);
        printf("A heart has departed...\n");
    }

    // In the rare chance of being released from the binding
    close(server_socket);
    return 0;
}