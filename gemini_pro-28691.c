//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

// Let's make it a bit spicy with some macros!
#define PORT 8080
#define MAX_BUF_SIZE 1024
#define HTTP_OK "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n"
#define HTML_BODY "<html><body><h1>SURPRISE! This is your very own web page!</h1></body></html>"

int main(void) {
    // Initializing a socket is like finding a door to the internet!
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Setting up the address for our server is like giving it a map to find its home on the internet.
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Binding the socket to the address is like connecting the door to the house.
    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) < 0) {
        perror("Error binding socket to address");
        exit(1);
    }

    // We listen for incoming requests like a waiter waiting for hungry customers!
    if (listen(server_socket, 5) < 0) {
        perror("Error listening for connections");
        exit(1);
    }

    // Ready for the party! Let's accept incoming connections.
    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("Error accepting connection");
            exit(1);
        }

        // Time to send some surprises!
        char buffer[MAX_BUF_SIZE];
        memset(buffer, 0, MAX_BUF_SIZE);
        snprintf(buffer, MAX_BUF_SIZE, "%s%s", HTTP_OK, HTML_BODY);

        // We send the surprise over the socket like a secret message through a tube!
        send(client_socket, buffer, strlen(buffer), 0);

        // We're not done yet! We need to close the door behind us.
        close(client_socket);
    }

    // We're done serving surprises for now. Time to pack up and leave.
    close(server_socket);
    return 0;
}