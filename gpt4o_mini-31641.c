//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: mind-bending
// server.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void die(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

int calculate(const char *expression) {
    // Simple evaluation function for arithmetic expressions
    int result = 0;
    char operator;
    int operand;

    sscanf(expression, "%d %c %d", &result, &operator, &operand);

    switch (operator) {
        case '+':
            result += operand;
            break;
        case '-':
            result -= operand;
            break;
        case '*':
            result *= operand;
            break;
        case '/':
            if (operand != 0)
                result /= operand;
            else
                return -1; // Division by zero
            break;
        default:
            return -1; // Unknown operator
    }
    return result;
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
        die("Socket failed");

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)))
        die("setsockopt failed");

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0)
        die("Bind failed");

    if (listen(server_fd, 3) < 0)
        die("Listen failed");

    printf("Waiting for connections on port %d...\n", PORT);

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0)
            die("Accept failed");

        int valread = read(new_socket, buffer, BUFFER_SIZE);
        buffer[valread] = '\0'; // Null terminate the buffer
        printf("Received challenge: %s\n", buffer);

        int result = calculate(buffer);
        if (result == -1) {
            strcpy(buffer, "Error in expression!");
        } else {
            sprintf(buffer, "Result: %d", result);
        }

        send(new_socket, buffer, strlen(buffer), 0);
        close(new_socket);
    }

    return 0;
}