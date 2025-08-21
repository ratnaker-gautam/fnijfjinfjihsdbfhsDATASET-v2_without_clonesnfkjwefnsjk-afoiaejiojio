//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 256

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int num1, num2;
    char operator;

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        read(client_socket, buffer, BUFFER_SIZE);
        
        if (strcmp(buffer, "exit") == 0) {
            printf("Client disconnected.\n");
            break;
        }
        
        sscanf(buffer, "%d %c %d", &num1, &operator, &num2);
        
        int result;
        switch (operator) {
            case '+': result = num1 + num2; break;
            case '-': result = num1 - num2; break;
            case '*': result = num1 * num2; break;
            case '/': 
                if (num2 != 0) 
                    result = num1 / num2; 
                else {
                    snprintf(buffer, BUFFER_SIZE, "Error: Division by zero");
                    write(client_socket, buffer, strlen(buffer));
                    continue;
                }
                break;
            default:
                snprintf(buffer, BUFFER_SIZE, "Error: Unknown operator");
                write(client_socket, buffer, strlen(buffer));
                continue;
        }
        
        snprintf(buffer, BUFFER_SIZE, "Result: %d", result);
        write(client_socket, buffer, strlen(buffer));
    }

    close(client_socket);
}

int main() {
    int server_fd, client_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d.\n", PORT);
    
    while ((client_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen))) {
        printf("Connected to client\n");
        handle_client(client_socket);
    }

    close(server_fd);
    return 0;
}