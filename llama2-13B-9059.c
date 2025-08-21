//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netinet/in.h>

#define PORT 8080

// Structure to store client and server information
struct client_info {
    int sock;
    char name[50];
};

// Function to handle client connections
void handle_client(int sock) {
    char buffer[256];
    int len;

    // Read client message
    printf("Client connected: %s\n", buffer);
    len = read(sock, buffer, 256);
    if (len < 0) {
        perror("Error reading from client");
        close(sock);
        return;
    }

    // Send random joke or quote
    srand(time(NULL));
    int joke_num = rand() % 10;
    if (joke_num == 0) {
        strcpy(buffer, "Here's a joke for you: Why was the math book sad? Because it had too many problems!");
    } else if (joke_num == 1) {
        strcpy(buffer, "Here's a quote for you: 'The only way to do great work is to love what you do.' - Steve Jobs!");
    } else {
        strcpy(buffer, "Here's a joke for you: Why did the tomato turn red? Because it saw the salad dressing!");
    }
    send(sock, buffer, strlen(buffer), 0);

    // Close connection
    close(sock);
}

// Function to handle server
void handle_server(int sock) {
    struct sockaddr_in client;
    socklen_t client_len = sizeof(client);
    int client_sock = accept(sock, (struct sockaddr *)&client, &client_len);

    // Spawn new thread for each client
    pthread_t thread;
    pthread_create(&thread, NULL, handle_client, (void *)&client_sock);

    // Close server socket
    close(sock);
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind server socket
    bind(sock, (struct sockaddr *)&server, sizeof(server));

    // Listen for incoming connections
    listen(sock, 3);

    // Accept incoming connections
    int client_sock = accept(sock, NULL, NULL);
    handle_server(client_sock);

    return 0;
}