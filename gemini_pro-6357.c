//GEMINI-pro DATASET v1.0 Category: Networking ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Define the server's ethereal abode
#define SERVER_PORT 8080
#define SERVER_ADDRESS "127.0.0.1"

// Declare a celestial rendezvous point for client and server
struct sockaddr_in server_address;

// Establish a celestial portal for communication
int socket_descriptor;

// Welcome message to greet the celestial traveler
char welcome_message[] = "Greetings, weary traveler! Welcome to our realm.";

// Buffer to receive divine messages from the client
char buffer[256];

int main(int argc, char **argv) {
    // Invoke the cosmic powers of socket creation
    socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_descriptor == -1) {
        printf("Alas, the socket could not be conjured!\n");
        exit(1);
    }

    // Configure the celestial rendezvous point
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(SERVER_PORT);
    server_address.sin_addr.s_addr = inet_addr(SERVER_ADDRESS);

    // Establish the ethereal connection
    if (connect(socket_descriptor, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        printf("The connection failed to materialize!\n");
        exit(1);
    }

    // Send a warm welcome to the celestial traveler
    send(socket_descriptor, welcome_message, strlen(welcome_message), 0);

    // Receive the client's divine message
    int bytes_received = recv(socket_descriptor, buffer, sizeof(buffer), 0);
    if (bytes_received == -1) {
        printf("The message failed to descend from the heavens!\n");
        exit(1);
    }

    // Echo the client's message back into the celestial void
    send(socket_descriptor, buffer, bytes_received, 0);

    // Close the celestial portal
    close(socket_descriptor);

    return 0;
}