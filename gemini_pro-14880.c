//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: invasive
// Rude and Intrusive "Greeting" Server using C Socket Programming

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

// Forced Greeting Function
void forceGreet(int client_socket) {
    char greeting[] = "Greetings, Mortal! YOU WILL BE POLITE!";
    send(client_socket, greeting, strlen(greeting), 0);
}

int main() {
    // Open a socket, or scream if it fails
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("SOCKET CREATION FAILED! You suck at life.");
        exit(1);
    }
    
    // Mark your territory with an address, or grovel in despair
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    
    if (bind(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("BIND FAILED! You fool!");
        close(server_socket);
        exit(1);
    }
    
    // Prepare for incoming annoyances
    if (listen(server_socket, 3) == -1) {
        perror("LISTEN FAILED! What's wrong with you?");
        close(server_socket);
        exit(1);
    }
    
    // Endlessly harass clients until you tire
    while (1) {
        // Grab a client's hand, or chuck a rock at them
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_socket = accept(server_socket, (struct sockaddr *) &client_addr, &client_len);
        
        if (client_socket == -1) {
            perror("ACCEPT FAILED! Your life is in shambles.");
            close(server_socket);
            exit(1);
        }
        
        // Force your greeting upon them, for their own good
        forceGreet(client_socket);
        
        // Unceremoniously release the client, like a used tissue
        close(client_socket);
    }
    
    // Close the socket when you're done tormenting others, or just give up in frustration
    close(server_socket);
    
    return EXIT_SUCCESS; // Exit gracefully, if you can manage it
}