//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handleRequest(int clientSocket) {
    char buffer[BUFFER_SIZE];
    read(clientSocket, buffer, sizeof(buffer) - 1);
    
    // Basic request parsing
    char method[16], path[256];
    sscanf(buffer, "%s %s", method, path);
    
    // Prepare response
    char response[BUFFER_SIZE];
    const char *header = "HTTP/1.1 200 OK\nContent-Type: text/html\n\n";
    char content[512];
    
    // Shape-shifting response based on URL path
    if (strcmp(path, "/circle") == 0) {
        snprintf(content, sizeof(content), "<html><body><h1>Circle</h1><p>This is a circle shape!</p></body></html>");
    } else if (strcmp(path, "/square") == 0) {
        snprintf(content, sizeof(content), "<html><body><h1>Square</h1><p>This is a square shape!</p></body></html>");
    } else if (strcmp(path, "/triangle") == 0) {
        snprintf(content, sizeof(content), "<html><body><h1>Triangle</h1><p>This is a triangle shape!</p></body></html>");
    } else {
        snprintf(content, sizeof(content), "<html><body><h1>Not Found</h1><p>Shape not recognized!</p></body></html>");
    }

    // Craft the complete response
    strcpy(response, header);
    strcat(response, content);
    
    // Send response
    write(clientSocket, response, strlen(response));
    
    close(clientSocket);
}

int main() {
    int serverSocket, clientSocket;
    struct sockaddr_in serverAddr, clientAddr;
    socklen_t addrlen = sizeof(clientAddr);

    // Creating socket
    if ((serverSocket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Setting up the server address structure
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);

    // Binding socket to the port
    if (bind(serverSocket, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) != 0) {
        perror("Bind failed");
        close(serverSocket);
        exit(EXIT_FAILURE);
    }

    // Listening for incoming connections
    if (listen(serverSocket, 5) != 0) {
        perror("Listen failed");
        close(serverSocket);
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    // Main loop to accept and handle requests
    while (1) {
        clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddr, &addrlen);
        if (clientSocket < 0) {
            perror("Client connection failed");
            continue;
        }

        handleRequest(clientSocket);
    }

    // Close server socket (this will never be reached in this loop)
    close(serverSocket);
    return 0;
}