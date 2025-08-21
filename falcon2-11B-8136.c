//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <signal.h>
#include <time.h>

int main() {
    // Set up the chat server
    int server_socket, new_socket, port_number, chars_read, i;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;
    char buffer[256];
    char message[256];

    // Set up the server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the socket to the server address
    bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr));

    // Listen for incoming connections
    listen(server_socket, 5);

    // Accept a new connection
    printf("Listening for connections...\n");
    new_socket = accept(server_socket, (struct sockaddr*)&client_addr, &client_len);
    printf("New connection from %s\n", inet_ntoa(client_addr.sin_addr));

    // Generate a random message for the client
    srand(time(NULL));
    for (i = 0; i < 10; i++) {
        int random_number = rand() % 100;
        sprintf(message, "Message %d: %d", i+1, random_number);
        send(new_socket, message, strlen(message), 0);
        printf("%s\n", message);
    }

    // Close the connection
    close(new_socket);

    return 0;
}