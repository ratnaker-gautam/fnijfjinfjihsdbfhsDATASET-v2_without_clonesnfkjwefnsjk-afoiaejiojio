//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

void summon_knight(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_received;

    // Greet the knight
    const char *greeting = "Hail, brave knight! State thy quest:\n";
    send(client_socket, greeting, strlen(greeting), 0);

    // Await the knight's response
    memset(buffer, 0, BUFFER_SIZE);
    bytes_received = recv(client_socket, buffer, BUFFER_SIZE - 1, 0);
    if (bytes_received < 0) {
        perror("Failed to receive message");
        close(client_socket);
        return;
    }

    // Echo the knight's quest
    printf("Knight's quest: %s", buffer);
    char *response = "Thou quest hath been noted. Proceed with valor!\n";
    send(client_socket, response, strlen(response), 0);

    // Send a farewell
    const char *farewell = "Fare thee well, brave knight!\n";
    send(client_socket, farewell, strlen(farewell), 0);
}

int main(void) {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Forge the server's socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set the servant's castle to accept knightly visitors
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to our noble castle's address
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Prepare for guests
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Listening failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("The gates of the castle are open. Awaiting knights...\n");

    while (1) {
        // Summon the knight when they arrive
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Failed to summon a knight");
            continue;
        }
        printf("A knight hath arrived!\n");
        
        // Engage with the knight
        summon_knight(client_socket);
        
        // Send the knight back to their quest
        close(client_socket);
    }

    // Close the server's socket (though this line may never be reached)
    close(server_socket);
    return 0;
}