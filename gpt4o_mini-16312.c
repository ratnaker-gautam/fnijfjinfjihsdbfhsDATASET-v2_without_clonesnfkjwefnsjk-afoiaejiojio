//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define MAX_CONNECTIONS 5
#define BUFFER_SIZE 1024
#define PORT 8080

void calculate_response(const char *request, char *response) {
    if (strstr(request, "GET") != NULL) {
        char *number_part = strstr(request, "/calculate/") + 12; // Start after /calculate/
        int num1, num2;
        char operator;

        sscanf(number_part, "%d%c%d", &num1, &operator, &num2);
        int result;

        switch (operator) {
            case '+':
                result = num1 + num2;
                sprintf(response, "HTTP/1.1 200 OK\nContent-Type: text/plain\n\nResult: %d\n", result);
                break;
            case '-':
                result = num1 - num2;
                sprintf(response, "HTTP/1.1 200 OK\nContent-Type: text/plain\n\nResult: %d\n", result);
                break;
            case '*':
                result = num1 * num2;
                sprintf(response, "HTTP/1.1 200 OK\nContent-Type: text/plain\n\nResult: %d\n", result);
                break;
            case '/':
                if (num2 != 0) {
                    result = num1 / num2;
                    sprintf(response, "HTTP/1.1 200 OK\nContent-Type: text/plain\n\nResult: %d\n", result);
                } else {
                    sprintf(response, "HTTP/1.1 400 Bad Request\nContent-Type: text/plain\n\nError: Division by Zero\n");
                }
                break;
            default:
                sprintf(response, "HTTP/1.1 400 Bad Request\nContent-Type: text/plain\n\nError: Unsupported Operator\n");
                break;
        }
    } else {
        sprintf(response, "HTTP/1.1 404 Not Found\nContent-Type: text/plain\n\nError: Not Found\n");
    }
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // Configuring the address struct
    address.sin_family = AF_INET; // IPv4
    address.sin_addr.s_addr = INADDR_ANY; // All interfaces
    address.sin_port = htons(PORT); // Port

    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listening for connections
    if (listen(server_fd, MAX_CONNECTIONS) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server running on http://localhost:%d\n", PORT);

    while (1) {
        // Accepting new connections
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Reading request
        read(new_socket, buffer, BUFFER_SIZE);
        printf("Received request:\n%s\n", buffer);

        // Preparing response
        char response[BUFFER_SIZE];
        calculate_response(buffer, response);

        // Sending response
        write(new_socket, response, strlen(response));
        printf("Response sent:\n%s\n", response);

        // Closing the socket
        close(new_socket);
        memset(buffer, 0, sizeof(buffer)); // Clear buffer
    }

    return 0;
}