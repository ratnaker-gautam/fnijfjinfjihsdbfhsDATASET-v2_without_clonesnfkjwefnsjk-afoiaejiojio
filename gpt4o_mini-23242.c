//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <math.h>

#define PORT 8080
#define BUF_SIZE 1024

void calculate_statistics(double *data, int n, double *mean, double *variance) {
    double sum = 0.0, sum_sq = 0.0;

    for (int i = 0; i < n; i++) {
        sum += data[i];
        sum_sq += data[i] * data[i];
    }
    
    *mean = sum / n;
    *variance = (sum_sq / n) - (*mean * *mean);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUF_SIZE] = {0};
    double data[BUF_SIZE];
    double mean, variance;

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET; // IPv4
    address.sin_addr.s_addr = INADDR_ANY; // Any incoming address
    address.sin_port = htons(PORT); // Port number

    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    
    // Start listening for connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d\n", PORT);

    while (1) {
        // Accept connection from client
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            continue;
        }

        printf("Connection established with client\n");

        // Read the data from client
        int n = read(new_socket, buffer, BUF_SIZE);
        buffer[n] = '\0'; // Null terminate the received data

        // Parse the received data
        char *token = strtok(buffer, ",");
        int i = 0;

        while (token != NULL) {
            data[i++] = atof(token); // Convert to double and store
            token = strtok(NULL, ",");
        }
        
        // Calculate statistics
        if (i > 0) {
            calculate_statistics(data, i, &mean, &variance);
        }

        // Prepare the result to send back
        char result[BUF_SIZE];
        snprintf(result, BUF_SIZE, "Mean: %.2f, Variance: %.2f\n", mean, variance);

        // Send the result back to the client
        send(new_socket, result, strlen(result), 0);
        printf("Statistics sent to client: %s", result);

        close(new_socket); // Close the client socket
    }

    close(server_fd); // Close the server socket
    return 0;
}