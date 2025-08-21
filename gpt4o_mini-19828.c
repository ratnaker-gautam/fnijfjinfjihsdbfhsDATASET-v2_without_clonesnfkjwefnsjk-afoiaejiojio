//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX 1024

void perform_calculation(int new_socket) {
    char buffer[MAX];
    double num1, num2;
    char operator;
    int n;

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        n = read(new_socket, buffer, sizeof(buffer));
        if (n <= 0) {
            printf("Client disconnected.\n");
            break;
        }

        if (sscanf(buffer, "%lf %c %lf", &num1, &operator, &num2) == 3) {
            double result;
            switch (operator) {
                case '+':
                    result = num1 + num2;
                    snprintf(buffer, sizeof(buffer), "Result: %lf\n", result);
                    break;
                case '-':
                    result = num1 - num2;
                    snprintf(buffer, sizeof(buffer), "Result: %lf\n", result);
                    break;
                case '*':
                    result = num1 * num2;
                    snprintf(buffer, sizeof(buffer), "Result: %lf\n", result);
                    break;
                case '/':
                    if (num2 != 0) {
                        result = num1 / num2;
                        snprintf(buffer, sizeof(buffer), "Result: %lf\n", result);
                    } else {
                        snprintf(buffer, sizeof(buffer), "Error: Division by zero\n");
                    }
                    break;
                default:
                    snprintf(buffer, sizeof(buffer), "Error: Unsupported operator\n");
                    break;
            }
        } else {
            snprintf(buffer, sizeof(buffer), "Error: Invalid input\n");
        }

        write(new_socket, buffer, strlen(buffer));
    }
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Setsockopt failed");
        exit(EXIT_FAILURE);
    }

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

    printf("Server is listening on port %d...\n", PORT);

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }
        printf("Connected to client.\n");
        perform_calculation(new_socket);
        close(new_socket);
    }

    close(server_fd);
    return 0;
}