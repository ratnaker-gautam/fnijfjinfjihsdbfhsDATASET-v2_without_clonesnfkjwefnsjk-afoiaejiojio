//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: mathematical
// server.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 256

void perform_operation(char *operation, float num1, float num2, char *result) {
    float res;
    if (strcmp(operation, "add") == 0) {
        res = num1 + num2;
        sprintf(result, "Result of addition: %f", res);
    } else if (strcmp(operation, "subtract") == 0) {
        res = num1 - num2;
        sprintf(result, "Result of subtraction: %f", res);
    } else if (strcmp(operation, "multiply") == 0) {
        res = num1 * num2;
        sprintf(result, "Result of multiplication: %f", res);
    } else if (strcmp(operation, "divide") == 0) {
        if (num2 != 0) {
            res = num1 / num2;
            sprintf(result, "Result of division: %f", res);
        } else {
            strcpy(result, "Error: Division by zero.");
        }
    } else {
        strcpy(result, "Error: Invalid operation.");
    }
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    
    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Bind socket
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d\n", PORT);
    
    // Accept incoming connection
    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, 
                        (socklen_t*)&addrlen)) < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        char operation[20];
        float num1, num2;
        char result[BUFFER_SIZE];

        // Read data from client
        read(new_socket, buffer, BUFFER_SIZE);
        sscanf(buffer, "%s %f %f", operation, &num1, &num2);

        // Perform the requested operation
        perform_operation(operation, num1, num2, result);
        
        // Send result back to client
        send(new_socket, result, strlen(result), 0);
        printf("Sent to client: %s\n", result);
        memset(buffer, 0, BUFFER_SIZE);
        memset(result, 0, BUFFER_SIZE);
    }

    close(new_socket);
    close(server_fd);
    return 0;
}