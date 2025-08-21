//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void perform_calculation(char *operation, double num1, double num2, double *result) {
    if (strcmp(operation, "add") == 0) {
        *result = num1 + num2;
    } else if (strcmp(operation, "subtract") == 0) {
        *result = num1 - num2;
    } else if (strcmp(operation, "multiply") == 0) {
        *result = num1 * num2;
    } else if (strcmp(operation, "divide") == 0) {
        if (num2 != 0) {
            *result = num1 / num2;
        } else {
            printf("Error: Division by zero.\n");
            *result = 0.0; // Setting a default value
        }
    } else {
        printf("Error: Unknown operation.\n");
        *result = 0.0; // Setting a default value
    }
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    
    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }
    
    address.sin_family = AF_INET; // IPv4
    address.sin_addr.s_addr = INADDR_ANY; // any incoming address
    address.sin_port = htons(PORT); // Port

    // Bind the socket to the address and port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening
    if (listen(server_fd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d...\n", PORT);

    // Accept incoming connections
    while ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen))) {
        double num1, num2, result;
        char operation[10];

        read(new_socket, buffer, BUFFER_SIZE);
        sscanf(buffer, "%lf %s %lf", &num1, operation, &num2);

        perform_calculation(operation, num1, num2, &result);
        
        // Send result back to client
        snprintf(buffer, BUFFER_SIZE, "Result: %.2lf", result);
        send(new_socket, buffer, strlen(buffer), 0);
        printf("Calculation performed: %lf %s %lf = %.2lf\n", num1, operation, num2, result);
        
        close(new_socket);
    }
    
    return 0;
}