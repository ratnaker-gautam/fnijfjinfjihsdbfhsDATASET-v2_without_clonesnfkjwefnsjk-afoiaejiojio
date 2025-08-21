//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    // Let's get the party started with a socket!
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == -1) {
        perror("Socket creation failed: ");
        exit(1);
    }

    // Now, let's set up our server's address.
    struct sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = INADDR_ANY;
    serverAddress.sin_port = htons(8080);

    // Time to bind our socket to the server's address.
    if (bind(serverSocket, (struct sockaddr *)&serverAddress, sizeof(serverAddress)) == -1) {
        perror("Socket binding failed: ");
        exit(1);
    }

    // Let's get ready to rock and roll by listening for incoming connections.
    if (listen(serverSocket, 5) == -1) {
        perror("Listening failed: ");
        exit(1);
    }

    printf("Our server is up and running, ready for the web's embrace!\n\n");

    // Buckle up, it's showtime! We'll keep listening for connections until we're told to stop.
    while (1) {
        // Time to accept an incoming connection.
        int clientSocket = accept(serverSocket, NULL, NULL);
        if (clientSocket == -1) {
            perror("Connection acceptance failed: ");
            continue;
        }

        // Let's handle this client in a separate thread.
        pid_t childPID = fork();
        if (childPID == -1) {
            perror("Fork failed: ");
            close(clientSocket);
            continue;
        }

        // In the child process, we'll serve the client.
        if (childPID == 0) {
            // Let's read the client's request.
            char request[1024];
            recv(clientSocket, request, sizeof(request), 0);

            // Time to craft a response.
            char response[] = "HTTP/1.1 200 OK\nContent-Type: text/html\n\n<h1>Hello from our rocking server!</h1>";

            // Sending our response to the client.
            send(clientSocket, response, strlen(response), 0);

            // All done with this client. Time to say goodbye.
            close(clientSocket);
            exit(0);
        }

        // In the parent process, we'll close the client socket.
        else {
            close(clientSocket);
        }
    }

    // If we somehow get out of the loop, we'll close our server socket.
    close(serverSocket);
    return 0;
}