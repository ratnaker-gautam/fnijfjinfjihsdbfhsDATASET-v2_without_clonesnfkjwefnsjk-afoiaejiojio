//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_BOOKS 5

const char *books[MAX_BOOKS] = {
    "1984 by George Orwell",
    "To Kill a Mockingbird by Harper Lee",
    "The Great Gatsby by F. Scott Fitzgerald",
    "Moby Dick by Herman Melville",
    "Pride and Prejudice by Jane Austen"
};

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int n;

    // Send the list of books to client
    int i;
    char book_list[BUFFER_SIZE] = "Available Books:\n";
    for (i = 0; i < MAX_BOOKS; i++) {
        strcat(book_list, books[i]);
        strcat(book_list, "\n");
    }

    send(client_socket, book_list, strlen(book_list), 0);

    // Wait for client request
    n = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
    buffer[n] = '\0';

    if (strcmp(buffer, "borrow") == 0) {
        // If the client requests to borrow a book
        send(client_socket, "Which book would you like to borrow?", 36, 0);
        
        n = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
        buffer[n] = '\0';

        char response[BUFFER_SIZE];
        if (strstr(book_list, buffer) != NULL) {
            sprintf(response, "You have successfully borrowed: %s\n", buffer);
        } else {
            sprintf(response, "Sorry, that book is not available.\n");
        }
        send(client_socket, response, strlen(response), 0);
    } else {
        send(client_socket, "Invalid Request!\n", 17, 0);
    }

    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;

    // Create socket
    if ((server_socket = socket(PF_INET, SOCK_STREAM, 0)) < 0) {
        error("Socket creation failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket to the specified port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Bind failed");
    }

    // Listen for incoming connections
    if (listen(server_socket, 10) < 0) {
        error("Listen failed");
    }
    printf("Library Server is running on port %d\n", PORT);

    while (1) {
        addr_size = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_size);
        if (client_socket < 0) {
            error("Client connection failed");
        }
        printf("Connected to client\n");

        // Handle a new client request
        handle_client(client_socket);
    }

    close(server_socket);
    return 0;
}