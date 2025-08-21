//GEMINI-pro DATASET v1.0 Category: Networking ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

// Let's create a cheerful little function to welcome messages
void greetMessage(char *message) {
    printf("\nHey there! I received your message: %s\n", message);
}

// And a function to bid farewell with a chuckle
void bidFarewell() {
    printf("\nOkay then, see you around! It's been a hoot.\n");
}

int main() {
    // First, let's set up a cozy spot to listen for messages
    int serverSocket, clientSocket;
    struct sockaddr_in serverAddress, clientAddress;
    socklen_t clientAddressSize;
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0) {
        perror("Oops, creating the socket didn't go as planned.\n");
        return -1;
    }

    memset(&serverAddress, 0, sizeof(serverAddress));
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = INADDR_ANY;
    serverAddress.sin_port = htons(8888);

    if (bind(serverSocket, (struct sockaddr *) &serverAddress, sizeof(serverAddress)) < 0) {
        perror("Binding the socket? Oh dear, not so easy!\n");
        return -1;
    }

    // Now, let's listen for some friendly chats
    if (listen(serverSocket, 5) < 0) {
        perror("Listening for connections? Not today, apparently.\n");
        return -1;
    }

    while (1) {
        clientAddressSize = sizeof(clientAddress);
        clientSocket = accept(serverSocket, (struct sockaddr *) &clientAddress, &clientAddressSize);
        if (clientSocket < 0) {
            perror("Accepting connections? Hmm, let's try again later.\n");
            continue;
        }

        char message[1024];
        recv(clientSocket, message, sizeof(message), 0);
        greetMessage(message);

        char *response = "Hello there, dear client! Your message brought a smile to my face.";
        send(clientSocket, response, strlen(response), 0);
        close(clientSocket);
    }

    close(serverSocket);
    bidFarewell();
    return 0;
}