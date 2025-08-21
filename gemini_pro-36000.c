//GEMINI-pro DATASET v1.0 Category: Networking ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

// Step into the cyber realm, traveler! Let's embark on a networking adventure.

// Our trusty steed: the server socket
int server_socket;

// A queue to hold requests from eager clients
int client_sockets[10];
int client_count = 0;

// The main event! Let's get this party started.
int main() {

    // Creating our server socket - the gateway to our digital kingdom
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Oops! Couldn't create the server socket. Time to troubleshoot!\n");
        return -1;
    }

    // Setting up our server's address - like the signpost to our digital home
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(8080); // Our magical port number

    // Binding our server socket to the address - like nailing the signpost in place
    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) != 0) {
        printf("Darn! Couldn't bind the server socket. Time to check the wiring!\n");
        return -1;
    }

    // Listening for clients - like a receptionist waiting for guests
    if (listen(server_socket, 10) != 0) {
        printf("Oops! Couldn't listen for clients. Looks like the door is locked!\n");
        return -1;
    }

    // The main loop - the heart of our networking adventure
    while (1) {

        // Accepting clients - welcoming them into our digital abode
        struct sockaddr_in client_address;
        int client_address_len = sizeof(client_address);
        int client_socket = accept(server_socket, (struct sockaddr *) &client_address, &client_address_len);
        if (client_socket != -1) {
            printf("Hooray! A new client has joined our merry band! Their IP address is: %s\n", inet_ntoa(client_address.sin_addr));

            // Adding the new client to our queue - like adding a chair for the new guest
            client_sockets[client_count] = client_socket;
            client_count++;

            // Sending a warm welcome to the client - like offering a cup of tea
            char *welcome_message = "Welcome to our humble digital abode! Make yourself at home!\n";
            send(client_socket, welcome_message, strlen(welcome_message), 0);
        }

        // Checking for messages from our clients - like reading their chatty emails
        for (int i = 0; i < client_count; i++) {
            char buffer[1024];
            int bytes_received = recv(client_sockets[i], buffer, sizeof(buffer), 0);

            // If the client sent a message - like a chatty email
            if (bytes_received > 0) {
                printf("Message received from client %d: %s\n", client_sockets[i], buffer);

                // Sending a response to the client - like replying to their email
                char *response = "Thank you for your message! We've got it loud and clear.\n";
                send(client_sockets[i], response, strlen(response), 0);
            }

            // If the client has disconnected - like they've left the chat
            else if (bytes_received == 0) {
                printf("Client %d has left the conversation. Farewell, dear traveler!\n", client_sockets[i]);

                // Removing the client from our queue - like taking away their chair
                client_sockets[i] = client_sockets[client_count - 1];
                client_count--;
            }
        }
    }

    // Closing the server socket - like locking the door when we're done
    close(server_socket);

    return 0;
}