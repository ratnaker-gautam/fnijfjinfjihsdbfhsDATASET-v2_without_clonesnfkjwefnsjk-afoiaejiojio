//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: complex
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
    int serverSocket, clientSocket;
    struct sockaddr_in serverAddress, clientAddress;
    char buffer[1024];
    socklen_t clientAddressLen;
    
    // The mystic art of creating a TCP socket
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == -1) {
        printf("Error: Couldn't create the socket");
        return -1;
    }
    
    // Configuring the server's own address and port
    memset(&serverAddress, 0, sizeof(serverAddress));
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    // Binding the socket to the server's address
    if (bind(serverSocket, (struct sockaddr *) &serverAddress, sizeof(serverAddress)) == -1) {
        printf("Error: Couldn't bind the socket to the address");
        return -1;
    }
    
    // Sending the server into a state of readiness, waiting for connections
    if (listen(serverSocket, 5) == -1) {
        printf("Error: Couldn't listen on the socket");
        return -1;
    }

    // The main loop of the server, accepting and serving client requests
    while (1) {
        clientAddressLen = sizeof(clientAddress);
        clientSocket = accept(serverSocket, (struct sockaddr *) &clientAddress, &clientAddressLen);
        if (clientSocket == -1) {
            printf("Error: Couldn't accept the client connection");
            continue;
        }

        // Handling the client request
        if (recv(clientSocket, buffer, sizeof(buffer), 0) == -1) {
            printf("Error: Couldn't receive data from the client");
            continue;
        }

        // Sending a response to the client
        snprintf(buffer, sizeof(buffer), "HTTP/1.1 200 OK\nContent-Type: text/html\n\n<h1>Hello, world!</h1>");
        if (send(clientSocket, buffer, strlen(buffer), 0) == -1) {
            printf("Error: Couldn't send data to the client");
            continue;
        }
    }

    // Goodbye, cruel world!
    close(clientSocket);
    close(serverSocket);
    return 0;
}