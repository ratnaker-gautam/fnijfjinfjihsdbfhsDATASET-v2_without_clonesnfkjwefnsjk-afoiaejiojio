//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];

    // Read the incoming message
    memset(buffer, 0, BUFFER_SIZE);
    read(client_socket, buffer, BUFFER_SIZE - 1);
    printf("~~~~~ Received request ~~~~~\n%s\n", buffer);

    // Basic HTML response
    const char *response_template = "HTTP/1.1 200 OK\r\n"
                                    "Content-Type: text/html\r\n"
                                    "Connection: close\r\n"
                                    "\r\n"
                                    "<html>\n"
                                    "<head><title>Cheerful C Server</title></head>\n"
                                    "<body>\n"
                                    "<h1>Hello from Your Cheerful C Web Server!</h1>\n"
                                    "<p>This server is programmed with love and joy!</p>\n"
                                    "<p>Enjoy your day! 😊</p>\n"
                                    "</body>\n"
                                    "</html>\n";

    write(client_socket, response_template, strlen(response_template));

    // Close the socket
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Creating socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("🍬 Socket creation failed!");
        return 1;
    }

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET; // IPv4
    server_addr.sin_addr.s_addr = INADDR_ANY; // Accept any incoming address
    server_addr.sin_port = htons(PORT); // Set port

    // Bind the socket to the port
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("😢 Bind failed!");
        return 1;
    }

    // Start listening for incoming connections
    if (listen(server_socket, 3) < 0) {
        perror("⚡️ Listen failed!");
        return 1;
    }

    printf("🎉 Happy Server is running on port %d! 🎉\n", PORT);
    printf("💻 Waiting for incoming connections...\n");

    while (1) {
        // Accept a connection
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("😮 Connection acceptance failed!");
            continue;
        }

        // Handle the client in a cheerful manner
        handle_client(client_socket);
    }

    // Close the server socket
    close(server_socket);
    printf("🥳 Server shutdown gracefully. See you next time! 🥳\n");
    return 0;
}