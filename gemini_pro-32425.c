//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: futuristic
// Welcome to the futuristic world of our custom C Client-Server Application!

#include <stdio.h>
#include <stdlib.h>
#ifndef WIN32
#include <unistd.h>
#endif
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// In the far future, our servers are quantum-powered!
#define SERVER_PORT 8000 // Quantum-entangled port
#define BUFFER_SIZE 1024 // Quantum-sized buffer

// Initiate a mind-boggling communication channel
int setup_server(void) {
    int server_socket;

    // Craft a celestial socket to listen for ethereal messages
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Error creating server socket");
        return -1;
    }

    // Choose a cosmic address for our server to reside
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(SERVER_PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Bind the ethereal socket to its celestial address
    int bind_status = bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address));
    if (bind_status == -1) {
        perror("Error binding server socket");
        return -1;
    }

    // Prepare the socket for interstellar connections
    int listen_status = listen(server_socket, 5); // Max 5 pending connections
    if (listen_status == -1) {
        perror("Error listening on server socket");
        return -1;
    }

    printf("Server initialized, awaiting transmissions at port %d\n", SERVER_PORT);

    return server_socket;
}

// Forge a connection with a distant client
int accept_client(int server_socket) {
    // Establish a quantum entanglement channel with the client
    struct sockaddr_in client_address;
    socklen_t client_address_length = sizeof(client_address);

    // Open a wormhole for communication
    int client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_length);
    if (client_socket == -1) {
        perror("Error accepting client connection");
        return -1;
    }

    printf("Client connected from %s:%d\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));

    return client_socket;
}

// Begin a cosmic exchange of messages
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];

    // Engage in a loop of interstellar communication
    while (1) {
        // Retrieve a message from the depths of space
        int recv_status = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (recv_status == -1) {
            perror("Error receiving from client");
            break;
        } else if (recv_status == 0) {
            // Transmission complete, client has disconnected
            printf("Client disconnected\n");
            break;
        }

        // Translate the message into intelligible language
        printf("Received from client: %s\n", buffer);

        // Craft a response message filled with cosmic wisdom
        char response[] = "Greetings, traveler from the stars. Your message has been received and understood.";

        // Transmit the response to the distant client
        int send_status = send(client_socket, response, strlen(response), 0);
        if (send_status == -1) {
            perror("Error sending to client");
            break;
        }

        printf("Response sent to client\n");
    }

    // Close the wormhole, ending the communication channel
    close(client_socket);
}

// Mainframe of our futuristic application
int main(void) {
    // Initialize the server, ready to receive transmissions
    int server_socket = setup_server();
    if (server_socket == -1) {
        return -1;
    }

    // Begin an infinite loop, forever welcoming new connections
    while (1) {
        // Establish a connection with a client from the cosmic void
        int client_socket = accept_client(server_socket);
        if (client_socket == -1) {
            break;
        }

        // Engage in a telepathic conversation with the client
        handle_client(client_socket);
    }

    // Close the server, ending the cosmic communication journey
    close(server_socket);
    return 0;
}