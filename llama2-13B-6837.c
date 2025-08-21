//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <netdb.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENT_CONNECTIONS 5

struct unit_conversion {
    char *name;
    double factor;
};

struct unit_conversion conversions[] = {
    {"inch", 2.54},
    {"foot", 12.0},
    {"yard", 36.0},
    {"mile", 5280.0},
    {"kg", 0.001},
    {"lb", 0.00220462},
    {"oz", 0.0283495},
    {"pound", 0.453592},
    {"degree_celsius", 100.0},
    {"degree_fahrenheit", 180.0},
    {"minute", 60.0},
    {"hour", 3600.0},
    {"day", 86400.0}
};

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming client connections
    if (listen(sock, MAX_CLIENT_CONNECTIONS) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming client connection
        if ((client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Read the client's request
        read(client_sock, buffer, 255);
        buffer[255] = '\0';

        // Convert the request into a unit conversion request
        if (strcmp(buffer, "convert") == 0) {
            // Get the unit to convert from and to
            char from_unit[256];
            char to_unit[256];
            double value;

            // Parse the input
            sscanf(buffer + 6, "%f %255s %255s", &value, from_unit, to_unit);

            // Perform the unit conversion
            double converted_value = value * conversions[atoi(from_unit)].factor / conversions[atoi(to_unit)].factor;

            // Send the converted value back to the client
            char converted_buffer[256];
            sprintf(converted_buffer, "%.2f %s", converted_value, to_unit);
            send(client_sock, converted_buffer, strlen(converted_buffer), 0);
        }

        // Close the client socket
        close(client_sock);
    }

    // Close the server socket
    close(sock);

    return 0;
}