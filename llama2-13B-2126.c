//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: retro
/*
 * Retro Socket Programming Example
 *
 * In the wild west of the internet, where connections are as unpredictable as a
 * cowboy's quick draw, we must use sockets to communicate with our fellow
 * pioneers. But don't worry, this program will keep you connected and
 * groovin' like a rootin'-tootin' cowpoke!
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080  // the port we'll be listenin' on, partner

int main() {
    // 1. Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        printf("Socket creation failed with error: %d\n", sock);
        return 1;
    }

    // 2. Set up the address structure
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY // bind to all available interfaces
    };

    // 3. Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Binding failed with error: %d\n", sock);
        return 1;
    }

    // 4. Listen for incoming connections
    if (listen(sock, 3) < 0) {
        printf("Listening failed with error: %d\n", sock);
        return 1;
    }

    printf("Listening on port %d...\n", PORT);

    // 5. Accept an incoming connection
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        printf("Accept failed with error: %d\n", client_sock);
        return 1;
    }

    printf("Connection accepted from client...\n");

    // 6. Read data from the client
    char buffer[256];
    int bytes_read = read(client_sock, buffer, 256);
    if (bytes_read < 0) {
        printf("Read failed with error: %d\n", bytes_read);
        return 1;
    }

    printf("Client message: %s\n", buffer);

    // 7. Write a response back to the client
    char* message = "Thanks for the message, partner!";
    int bytes_written = write(client_sock, message, strlen(message));
    if (bytes_written < 0) {
        printf("Write failed with error: %d\n", bytes_written);
        return 1;
    }

    printf("Response sent to client...\n");

    // 8. Close the sockets
    close(sock);
    close(client_sock);

    return 0;
}