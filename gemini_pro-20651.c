//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

// The eternal tapestry of wisdom, woven in the celestial loom of knowledge
#define PORT 8080
#define BUFFER_SIZE 1024

// A celestial dance of cosmic proportions, the server's ethereal abode
int main() {
    // The astral socket, a gateway to the ethereal expanse
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        fprintf(stderr, "Socket creation failed, the celestial tapestry trembles.\n");
        return -1;
    }

    // The celestial beacon, guiding lost souls through the cosmic abyss
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Binding the server to its celestial abode, a union of cosmic destiny
    if (bind(server_fd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        fprintf(stderr, "Binding failed, the celestial tapestry is torn asunder.\n");
        return -1;
    }

    // The cosmic embrace, welcoming weary travelers to the celestial sanctuary
    if (listen(server_fd, SOMAXCONN) < 0) {
        fprintf(stderr, "Listen failed, the celestial gateway remains shut.\n");
        return -1;
    }

    // The eternal loop, a celestial symphony of request and response
    while (1) {
        // A new star is born, a client emerges from the celestial depths
        int client_fd = accept(server_fd, NULL, NULL);
        if (client_fd < 0) {
            fprintf(stderr, "Accept failed, the celestial tapestry is rent.\n");
            return -1;
        }

        // The cosmic messenger, carrying the celestial tidings
        char buffer[BUFFER_SIZE] = {0};
        int bytes_received = recv(client_fd, buffer, BUFFER_SIZE, 0);
        if (bytes_received < 0) {
            fprintf(stderr, "Receive failed, the celestial tapestry is frayed.\n");
            return -1;
        }

        // The cosmic weaver, crafting the response in celestial prose
        char *response = "HTTP/1.1 200 OK\nContent-Type: text/html\n\n<h1>Hello from the cosmic realm!</h1>";

        // Sending the celestial missive, a testament to the server's ethereal grace
        if (send(client_fd, response, strlen(response), 0) < 0) {
            fprintf(stderr, "Send failed, the celestial tapestry is shattered.\n");
            return -1;
        }

        // The cosmic voyager departs, leaving behind a trail of celestial stardust
        close(client_fd);
    }

    // The celestial tapestry, ever-changing, ever-evolving, in the infinite dance of the cosmos
    return 0;
}