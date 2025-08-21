//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define MAX_CLIENTS 1
#define BUFFER_SIZE 256

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int num1, num2, answer, client_answer;
    char operator;
    char response[BUFFER_SIZE];
    
    // Recursively ask questions until "exit" is received
    while (1) {
        // Generate two random numbers and a random operator
        num1 = rand() % 100;
        num2 = rand() % 100;
        operator = (rand() % 2) ? '+' : '-';

        // Compute the correct answer
        if (operator == '+') {
            answer = num1 + num2;
        } else {
            answer = num1 - num2;
        }

        // Prepare the question to send to the client
        snprintf(buffer, sizeof(buffer), "What is %d %c %d? (type 'exit' to quit): ", num1, operator, num2);
        send(client_socket, buffer, strlen(buffer), 0);
        
        // Receive the client's answer
        memset(buffer, 0, sizeof(buffer));
        recv(client_socket, buffer, sizeof(buffer), 0);

        // Check if the client wants to exit
        if (strcmp(buffer, "exit\n") == 0) {
            snprintf(response, sizeof(response), "Goodbye!\n");
            send(client_socket, response, strlen(response), 0);
            break;
        }

        // Convert the client's answer to an integer
        client_answer = atoi(buffer);
        
        // Check the answer and respond to the client
        if (client_answer == answer) {
            snprintf(response, sizeof(response), "Correct!\n");
        } else {
            snprintf(response, sizeof(response), "Wrong! The correct answer was %d.\n", answer);
        }
        
        send(client_socket, response, strlen(response), 0);
    }

    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;

    // Seed the random number generator
    srand(time(0));

    // Create the server socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address struct
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the specified port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Listening failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d\n", PORT);

    // Accept a client connection and handle it
    addr_size = sizeof(client_addr);
    if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_size)) < 0) {
        perror("Accepting client failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Client connected.\n");
    
    // Handle the client with a recursive function
    handle_client(client_socket);
    
    // Close the server socket
    close(server_socket);

    return 0;
}