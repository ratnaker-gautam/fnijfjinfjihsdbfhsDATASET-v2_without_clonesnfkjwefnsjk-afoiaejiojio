//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: distributed
// server.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_BUFFER 1024

void perform_operation(char* operation, char* response) {
    double num1, num2, result;
    char op;

    // Parse the operation string
    sscanf(operation, "%lf %c %lf", &num1, &op, &num2);

    switch (op) {
        case '+':
            result = num1 + num2;
            sprintf(response, "Result: %.2lf", result);
            break;
        case '-':
            result = num1 - num2;
            sprintf(response, "Result: %.2lf", result);
            break;
        case '*':
            result = num1 * num2;
            sprintf(response, "Result: %.2lf", result);
            break;
        case '/':
            if (num2 != 0) {
                result = num1 / num2;
                sprintf(response, "Result: %.2lf", result);
            } else {
                sprintf(response, "Error: Division by zero");
            }
            break;
        default:
            sprintf(response, "Error: Unknown operation");
    }
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[MAX_BUFFER] = {0};
    char response[MAX_BUFFER];

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d\n", PORT);
    
    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, 
                    (socklen_t*)&addrlen)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Reading operation from client
        read(new_socket, buffer, MAX_BUFFER);
        printf("Received operation: %s\n", buffer);

        // Performing operation and generating response
        perform_operation(buffer, response);
        
        // Sending response back to the client
        send(new_socket, response, strlen(response), 0);
        printf("Response sent: %s\n", response);
        
        // Clearing buffer for the next operation
        memset(buffer, 0, sizeof(buffer));
        close(new_socket);
    }
    
    return 0;
}