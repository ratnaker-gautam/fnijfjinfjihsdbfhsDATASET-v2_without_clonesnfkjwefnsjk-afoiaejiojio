//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: curious
// Introducing the enigmatic "Message Embarkation Terminal" (MET)!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>

// Predefine these magical incantations:
#define LISTEN_PORT 9090
#define MAX_CONNECTIONS 5
#define BUFFER_SIZE 1024

// Behold, the "prepare_ship_for_voyage" ceremony!
int prepare_ship_for_voyage() {
    // Captain, it's time to set sail! Let's build our mighty vessel.
    int listening_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listening_socket < 0) {
        // Oh no, the shipyard is closed!
        perror("socket");
        exit(1);
    }

    // Engineer, optimize our ship's engines!
    int reuse_address = 1;
    setsockopt(listening_socket, SOL_SOCKET, SO_REUSEADDR, &reuse_address, sizeof(int));

    // Helmsman, chart our course for the high seas!
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(LISTEN_PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Captain, secure the ship and prepare for passengers!
    if (bind(listening_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        // Avast! The harbor master denied us passage!
        perror("bind");
        exit(1);
    }

    // Bosun, hoist the sails and await the weary travelers!
    if (listen(listening_socket, MAX_CONNECTIONS) < 0) {
        // Curse ye! The seas are unforgiving!
        perror("listen");
        exit(1);
    }

    // Return the key to the vessel, ready for the voyage ahead.
    return listening_socket;
}

// Behold, the "receive_message_from_distant_lands" ritual!
int receive_message_from_distant_lands(int connected_socket) {
    // First mate, prepare the hold for the incoming cargo!
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    // Navigator, guide us through the treacherous waters!
    int bytes_received = recv(connected_socket, buffer, BUFFER_SIZE, 0);
    if (bytes_received < 0) {
        // Avast! The winds are against us!
        perror("recv");
        return -1;
    } else if (bytes_received == 0) {
        // Land ho! The ship has reached its destination.
        return 0;
    }

    // Announce the arrival of the long-awaited missive!
    printf("Message received from distant shores: %s\n", buffer);

    // Return the number of messages received, a testament to our voyage's success.
    return bytes_received;
}

// Behold, the "main_voyage" expedition!
int main() {
    // Prepare our noble vessel for its grand adventure!
    int listening_socket = prepare_ship_for_voyage();

    // Sailors, gather around! Let the voyage commence!
    while (1) {
        // Navigator, scan the horizon for approaching vessels!
        struct sockaddr_in client_address;
        socklen_t client_address_size = sizeof(client_address);
        int connected_socket = accept(listening_socket, (struct sockaddr *)&client_address, &client_address_size);
        if (connected_socket < 0) {
            // The storm rages, and we must retreat!
            perror("accept");
            continue;
        }

        // Sailors, hoist the sails and prepare for a new journey!
        int bytes_received = receive_message_from_distant_lands(connected_socket);
        if (bytes_received < 0) {
            // The seas are treacherous, and we must abandon this vessel!
            close(connected_socket);
            continue;
        }

        // Land ho! The message has been delivered to its intended shores!
        close(connected_socket);
    }

    // Farewell, brave sailors! Our voyage has come to an end.
    close(listening_socket);

    // Sailors, sing a sea shanty as we return to port!
    printf("Voyage complete, messages delivered across the vast expanse!\n");

    // Raise a toast to our adventures, and may the winds ever be in our favor!
    return 0;
}