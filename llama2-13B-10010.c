//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Structure to hold the unit conversion data
struct unit_conv {
    char *name;
    char *symbol;
    double factor;
};

// Array to hold the unit conversion data
struct unit_conv units[] = {
    {"meter", "m", 1.0},
    {"foot", "ft", 0.3048},
    {"inch", "in", 0.0254},
    {"kilogram", "kg", 1.0},
    {"pound", "lb", 0.453592},
    {"ounce", "oz", 0.0283495},
    {"gram", "g", 0.001},
    {"millimeter", "mm", 0.001},
    {"centimeter", "cm", 0.01},
    {"kilobyte", "KB", 1.024},
    {"megabyte", "MB", 1024.0},
    {"gigabyte", "GB", 1024.0 * 1024.0},
    {"terabyte", "TB", 1024.0 * 1024.0 * 1024.0},
    {"fahrenheit", "°F", 1.8 * 1.0 / 32.0},
    {"celsius", "°C", 1.0 / 32.0},
    {"kelvin", "K", 1.0 / 273.15}
};

// Function to convert a value from one unit to another
double convert(double value, char *from_unit, char *to_unit) {
    int i = 0;
    for (i = 0; i < sizeof(units) / sizeof(struct unit_conv); i++) {
        if (strcmp(from_unit, units[i].name) == 0) {
            break;
        }
    }
    if (i == sizeof(units) / sizeof(struct unit_conv)) {
        printf("Invalid unit: %s\n", from_unit);
        return 0;
    }
    double factor = units[i].factor;
    return value * factor / units[i].factor;
}

// Function to handle client requests
void handle_request(int sock) {
    char buffer[256];
    int bytes_read = read(sock, buffer, 256);
    if (bytes_read < 0) {
        perror("read");
        close(sock);
        return;
    }
    char *command = buffer;
    char *unit_from = strtok(command, " ");
    char *unit_to = strtok(NULL, " ");
    double value = strtod(command, NULL);
    if (unit_from == NULL || unit_to == NULL || value == 0) {
        printf("Invalid input: %s\n", command);
        close(sock);
        return;
    }
    double result = convert(value, unit_from, unit_to);
    char result_str[256];
    snprintf(result_str, 256, "%.2f %s", result, unit_to);
    send(sock, result_str, strlen(result_str), 0);
    close(sock);
}

// Function to handle server requests
void handle_connection(int sock) {
    char buffer[256];
    int bytes_read = read(sock, buffer, 256);
    if (bytes_read < 0) {
        perror("read");
        close(sock);
        return;
    }
    char *command = buffer;
    char *unit_from = strtok(command, " ");
    char *unit_to = strtok(NULL, " ");
    double value = strtod(command, NULL);
    if (unit_from == NULL || unit_to == NULL || value == 0) {
        printf("Invalid input: %s\n", command);
        close(sock);
        return;
    }
    double result = convert(value, unit_from, unit_to);
    char result_str[256];
    snprintf(result_str, 256, "%.2f %s", result, unit_to);
    send(sock, result_str, strlen(result_str), 0);
    close(sock);
}

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }
    // Set up the server address
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };
    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }
    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen");
        exit(1);
    }
    printf("UnitConverter listening on port %d...\n", PORT);
    while (1) {
        // Accept an incoming connection
        int client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept");
            exit(1);
        }
        // Handle the client request
        handle_request(client_sock);
        close(client_sock);
    }
    return 0;
}