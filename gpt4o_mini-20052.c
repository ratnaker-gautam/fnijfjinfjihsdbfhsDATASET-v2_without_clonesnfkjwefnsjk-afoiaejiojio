//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

const char *html_response = "HTTP/1.1 200 OK\nContent-Type: text/html\n\n\
<!DOCTYPE html>\
<html>\
<head><title>Welcome</title></head>\
<body>\
<h1>Welcome to My Curious Web Server!</h1>\
<p>Serve the unexpected!</p>\
</body>\
</html>";

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];

    // Read the HTTP request from the client
    read(client_socket, buffer, sizeof(buffer) - 1);
    printf("Received request:\n%s\n", buffer);  // Display the magical request

    // Send the HTTP response
    write(client_socket, html_response, strlen(html_response));
    printf("Sent response to the curious client!\n");
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    
    // Create a socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed!");
        return EXIT_FAILURE;
    }
    
    // Set up the server address structure
    server_addr.sin_family = AF_INET;          
    server_addr.sin_addr.s_addr = INADDR_ANY; 
    server_addr.sin_port = htons(PORT);         

    // Bind the socket to the port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed!");
        close(server_socket);
        return EXIT_FAILURE;
    }

    // Start listening for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("Listen failed!");
        close(server_socket);
        return EXIT_FAILURE;
    }

    printf("Curious Web Server is running on port %d...\n", PORT);

    // Accept connections in a mystical loop
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Client connection failed!");
            continue;  // On failure, keep spinning in the loop
        }

        // The client connects to our warm abode!
        printf("A curious visitor has arrived!\n");

        // Handle the client's request and response
        handle_client(client_socket);
        close(client_socket);  // Close the door after welcoming
        printf("Farewell to our curious client!\n");
    }

    // We shall never reach here since the loop is infinite!
    close(server_socket);
    return EXIT_SUCCESS;
}