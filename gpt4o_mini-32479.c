//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUF_SIZE 1024

void perform_calculation(char* request, char* response) {
    double num1, num2;
    char operation;

    sscanf(request, "%lf %c %lf", &num1, &operation, &num2);

    switch (operation) {
        case '+':
            sprintf(response, "Result: %.2lf", num1 + num2);
            break;
        case '-':
            sprintf(response, "Result: %.2lf", num1 - num2);
            break;
        case '*':
            sprintf(response, "Result: %.2lf", num1 * num2);
            break;
        case '/':
            if (num2 != 0)
                sprintf(response, "Result: %.2lf", num1 / num2);
            else
                strcpy(response, "Error: Division by zero");
            break;
        default:
            strcpy(response, "Error: Unknown operation");
            break;
    }
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUF_SIZE] = {0};
    char response[BUF_SIZE];

    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }

    // Prepare the sockaddr_in structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d...\n", PORT);

    // Accept and handle incoming connections
    while ((client_fd = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen))) {
        printf("Connection established with client.\n");

        ssize_t valread = read(client_fd, buffer, BUF_SIZE);
        printf("Received from client: %s\n", buffer);

        // Perform calculation
        perform_calculation(buffer, response);
        
        // Send response back to client
        send(client_fd, response, strlen(response), 0);
        printf("Response sent to client: %s\n", response);

        close(client_fd);
    }

    // Close the server socket
    close(server_fd);
    return 0;
}