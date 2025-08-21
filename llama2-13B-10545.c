//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8888

struct unit {
    char name[20];
    double value;
};

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_fd[2];

    // Initialize the unit converter
    struct unit unit[5] = {
        {"m", 1},
        {"cm", 0.01},
        {"miles", 1.609344},
        {"km", 0.001},
        {"ft", 0.3048}
    };

    // Create the socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Create the client address
    client_addr.sin_family = AF_INET;
    client_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.2", &client_addr.sin_addr);

    // Create the socket pair
    if (socketpair(AF_INET, SOCK_STREAM, 0, client_fd) < 0) {
        perror("socketpair failed");
        exit(1);
    }

    // Bind the server socket
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        if (accept(sock, (struct sockaddr *)&client_addr, &client_len) < 0) {
            perror("accept failed");
            exit(1);
        }

        // Read the client's unit request
        char request[100];
        read(client_fd[0], request, 100);

        // Find the corresponding unit in the array
        int i = 0;
        for (; i < sizeof(unit) / sizeof(unit[0]); i++) {
            if (strcmp(request, unit[i].name) == 0) {
                break;
            }
        }

        // Convert the value to the requested unit
        double value = unit[i].value;
        double converted_value = value * (double)unit[i].value;

        // Send the converted value back to the client
        char converted_request[20];
        snprintf(converted_request, 20, "%.2f %s", converted_value, unit[i].name);
        write(client_fd[1], converted_request, strlen(converted_request));

        // Close the socket
        close(client_fd[1]);
    }

    return 0;
}