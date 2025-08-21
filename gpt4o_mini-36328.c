//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Function to convert Celsius to Fahrenheit
float convertToFahrenheit(float celsius) {
    return (celsius * 9 / 5) + 32;
}

// Server function
void start_server() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Configuring settings of the server
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    
    // Putting the server in listen mode
    if (listen(server_fd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d...\n", PORT);

    while (1) {
        // Accepting new connections
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            continue;
        }
        
        // Reading value from client
        read(new_socket, buffer, BUFFER_SIZE);
        float celsius = atof(buffer);
        float fahrenheit = convertToFahrenheit(celsius);
        
        // Sending back the converted value
        snprintf(buffer, sizeof(buffer), "%.2f", fahrenheit);
        send(new_socket, buffer, strlen(buffer), 0);
        close(new_socket);
    }
}

// Client function
void start_client(float celsius) {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE] = {0};
    
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("\n Socket creation error \n");
        return;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    
    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        printf("\nInvalid address/ Address not supported \n");
        return;
    }
    
    // Connect to the server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("\nConnection Failed \n");
        return;
    }

    // Sending the temperature in Celsius
    snprintf(buffer, sizeof(buffer), "%.2f", celsius);
    send(sock, buffer, strlen(buffer), 0);
    
    // Reading the server response
    read(sock, buffer, BUFFER_SIZE);
    printf("Temperature in Fahrenheit: %s\n", buffer);
    
    // Closing the socket
    close(sock);
}

int main() {
    // Starting the server in a separate process
    if (fork() == 0) {
        start_server();
    }

    // Delay to ensure server starts before client (not ideal, but simple)
    sleep(1);
    
    // Example usage of the client
    float celsiusValues[] = {0.0, 25.0, 100.0};
    for (int i = 0; i < sizeof(celsiusValues) / sizeof(celsiusValues[0]); i++) {
        start_client(celsiusValues[i]);
    }

    return 0;
}