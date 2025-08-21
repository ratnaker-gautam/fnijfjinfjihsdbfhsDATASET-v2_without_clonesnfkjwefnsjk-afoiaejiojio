//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: inquisitive
// A beacon of curiosity, this C web server sets sail into the vast expanse of HTTP!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Behold, the port where our server shall anchor!
#define PORT 8080

// Welcome aboard! Join us on an extraordinary HTTP adventure.
int main() {
    // Cast your nets wide, dear socket!
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0) {
        perror("Alas, our socket journey has encountered an unforeseen snag!");
        return EXIT_FAILURE;
    }

    // Set sail with our trusty server address.
    // It's like a treasure map, guiding us to our destination.
    struct sockaddr_in serverAddress;
    memset(&serverAddress, 0, sizeof(serverAddress));
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = INADDR_ANY;
    serverAddress.sin_port = htons(PORT);

    // Bind our server to its address, like a ship tying to its dock.
    int bindResult = bind(serverSocket, (struct sockaddr *) &serverAddress, sizeof(serverAddress));
    if (bindResult < 0) {
        perror("Avast! Our ship could not find its mooring!");
        return EXIT_FAILURE;
    }

    // Listen for the gentle whispers of incoming connections.
    // Let our server become a beacon, calling to explorers across the network.
    int listenResult = listen(serverSocket, 5);
    if (listenResult < 0) {
        perror("Alas, our ship cannot hear the distant calls!");
        return EXIT_FAILURE;
    }

    printf("Behold! Our server is now a listening vessel, ready to embark on HTTP adventures.\n");

    // Let us set forth on our endless quest, handling each incoming request.
    while (1) {
        // Prepare a sturdy vessel to carry the incoming message.
        int clientSocket = accept(serverSocket, NULL, NULL);
        if (clientSocket < 0) {
            perror("Our ship has encountered a lost voyager!");
            continue;
        }

        // Ahoy! A message awaits our decoding!
        char request[1024];
        int receiveResult = recv(clientSocket, request, sizeof(request), 0);
        if (receiveResult < 0) {
            perror("Our ship could not decipher the message!");
            continue;
        }

        // Let us now craft a hearty response, filled with treasures of HTML.
        char *response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<h1>Avast, matey! Ye've found our treasure!</h1>";
        int sendResult = send(clientSocket, response, strlen(response), 0);
        if (sendResult < 0) {
            perror("Our ship could not deliver the treasure!");
            continue;
        }

        // Bid farewell to our fellow voyager, may they sail on with newfound knowledge.
        close(clientSocket);
    }

    // When our journey reaches its end, let us release the anchors and sail no more.
    close(serverSocket);
    return EXIT_SUCCESS;
}