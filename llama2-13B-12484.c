//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(void) {
    int sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Read data from the client
        read(client_sock, buffer, 256);
        printf("Client message: %s\n", buffer);

        // Convert the unit of measurement
        if (strcmp(buffer, "temperature") == 0) {
            double temperature = atof(buffer);
            char *unit = "celsius";
            if (temperature > 0) {
                unit = "fahrenheit";
            }
            printf("Temperature in %s: %f\n", unit, temperature);
        } else if (strcmp(buffer, "distance") == 0) {
            double distance = atof(buffer);
            char *unit = "meters";
            if (distance > 0) {
                unit = "feet";
            }
            printf("Distance in %s: %f\n", unit, distance);
        } else {
            printf("Invalid unit. Please try again.\n");
        }

        // Send the converted unit back to the client
        char *message = "Unit converted!";
        send(client_sock, message, strlen(message), 0);

        // Close the client socket
        close(client_sock);
    }

    return 0;
}