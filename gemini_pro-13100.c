//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: immersive
// Our valiant steed, the HTTP proxy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define MAX_BUF 1024 // The treasure chest for our messages

// The grand entrance: Gateway to the Virtual Realm
int main() {
    int server_sock, client_sock; // Portals to the digital expanse
    struct sockaddr_in server_addr, client_addr; // Coordinates of our realms
    char buf[MAX_BUF]; // The secret missives we shall carry

    // Forging the server's stronghold
    if ((server_sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Gateway malfunction!");
        exit(1);
    }

    server_addr.sin_family = AF_INET; // Protocol of our realm
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY); // Welcome vessels from all shores
    server_addr.sin_port = htons(8080); // The lighthouse guiding us through the stormy seas

    // Binding the server to its port, like a beacon in the digital night
    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Portals sealed!");
        exit(1);
    }

    // Unfurling our banners, ready for incoming connections
    if (listen(server_sock, 5) == -1) { // Five eager vessels may approach
        perror("Gatekeeper slumbering!");
        exit(1);
    }

    while (1) { // Our endless vigil, guarding the digital realm
        socklen_t client_len = sizeof(client_addr);

        // A new ship on the horizon! Greetings, weary traveler!
        if ((client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &client_len)) == -1) {
            perror("Disembarkation failed!");
            continue;
        }

        // Unfurling the captain's log, eager to decipher its secrets
        int bytes_read = recv(client_sock, buf, MAX_BUF, 0);
        if (bytes_read == -1) {
            perror("Message lost in the void!");
            close(client_sock);
            continue;
        }

        // Through the portal, into the unknown depths
        if (write(client_sock, buf, bytes_read) == -1) {
            perror("Echoes fading into silence!");
            close(client_sock);
            continue;
        }

        close(client_sock); // Farewell, brave vessel, may your onward journey be prosperous
    }

    close(server_sock); // Sealing the gateway, our duty fulfilled
    return 0;
}