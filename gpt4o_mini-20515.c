//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_BUFFER 1024

// Book catalog structure
typedef struct {
    char title[50];
    char genre[20];
} Book;

// The grand library of magical tomes
Book library[] = {
    {"The Invisible Man", "Science Fiction"},
    {"The Alchemist", "Adventure"},
    {"The Time Machine", "Science Fiction"},
    {"The Hobbit", "Fantasy"},
    {"Pride and Prejudice", "Romance"},
    {"Harry Potter and the Sorcerer's Stone", "Fantasy"},
    {"1984", "Dystopia"},
    {"To Kill a Mockingbird", "Classic"},
};

int total_books = sizeof(library) / sizeof(Book);

// Server implementation
void magicalLibraryServer() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[MAX_BUFFER] = {0};

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Preparing the sockaddr structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("The Mystical Library Server is now running on port %d.\n", PORT);

    while (1) {
        printf("Waiting for a curious librarian...\n");
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accepting connection failed");
            exit(EXIT_FAILURE);
        }
        
        // Clear the buffer
        memset(buffer, 0, MAX_BUFFER);
        
        // Get the request from the librarian
        read(new_socket, buffer, MAX_BUFFER);
        printf("Received request for genre: %s\n", buffer);
        
        // Respond to the librarian
        char response[MAX_BUFFER] = "Here's what we have in our shelves:\n";
        int found = 0;

        // Search the library for requested genre
        for (int i = 0; i < total_books; i++) {
            if (strcasecmp(library[i].genre, buffer) == 0) {
                strcat(response, library[i].title);
                strcat(response, "\n");
                found = 1;
            }
        }

        if (!found) {
            strcat(response, "No tomes found for this genre.\n");
        }

        // Send the list of books to the librarian
        send(new_socket, response, strlen(response), 0);
        printf("Response sent to the librarian.\n");

        // Close the socket
        close(new_socket);
    }
}

// Client implementation
void curiousLibrarian() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char * genres[] = {"Science Fiction", "Fantasy", "Adventure", "Romance", "Dystopia", "Mystery"};
    char buffer[MAX_BUFFER] = {0};

    // Creating socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("\n Socket creation error \n");
        return;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        printf("\nInvalid address/ Address not supported \n");
        return;
    }

    // Connecting to the server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("\nConnection Failed \n");
        return;
    }

    // Making random genre requests
    for (int i = 0; i < 3; i++) {
        printf("The librarian requests books of genre: %s\n", genres[i]);
        send(sock, genres[i], strlen(genres[i]), 0);
        // Wait a moment for a response
        sleep(1);
        
        // Clear the buffer
        memset(buffer, 0, MAX_BUFFER);
        read(sock, buffer, MAX_BUFFER);
        printf("Server Response:\n%s\n", buffer);
    }
    
    // Close the socket
    close(sock);
}

// Main function to spawn the magical adventures
int main() {
    pid_t fork_id = fork();

    if (fork_id == 0) {
        // Child process to run the server
        magicalLibraryServer();
    } else {
        // Parent process gets to be the curious librarian
        sleep(1); // Wait for server to be ready
        curiousLibrarian();
    }

    return 0;
}