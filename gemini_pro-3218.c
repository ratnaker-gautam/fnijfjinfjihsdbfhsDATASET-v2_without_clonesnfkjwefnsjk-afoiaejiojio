//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Let's start the party!
int main() {
    // I'm the socket server, ready to rock 'n' roll!
    int server_socket, client_socket;
    int server_port = 8080; // Let's groove on port 8080
    struct sockaddr_in server_addr, client_addr;
    int addr_len = sizeof(struct sockaddr_in);
    
    // Creating the server socket, like a DJ setting up the stage
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed. Bummer!");
        return -1;
    }
    
    // Time to set up our server's address, like a band setting up their gear
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Ready to jam with anyone who tunes in
    server_addr.sin_port = htons(server_port);
    
    // Binding the socket to the address, like the band plugging into the sound system
    if (bind(server_socket, (struct sockaddr *)&server_addr, addr_len) < 0) {
        perror("Bind failed. Can't get the party started!");
        return -1;
    }
    
    // Ready to listen for incoming connections, like the band waiting for the crowd to arrive
    if (listen(server_socket, 5) < 0) {
        perror("Listen failed. The show can't go on!");
        return -1;
    }
    
    // Now, let's welcome the clients, like the band inviting fans on stage
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Accept failed. No one's dancing with us!");
            continue;
        }
        
        printf("Client connected: %s\n", inet_ntoa(client_addr.sin_addr));
        
        // Time to send some beats, like the band playing their hearts out
        char *message = "Welcome to the party! Let's rock!";
        if (send(client_socket, message, strlen(message), 0) < 0) {
            perror("Send failed. The music can't be heard!");
            close(client_socket);
            continue;
        }
        
        // Let's keep the party going, like the band playing encore after encore
        close(client_socket);
    }
    
    // When the party's over, let's clean up, like the band packing up their instruments
    close(server_socket);
    
    return 0;
}