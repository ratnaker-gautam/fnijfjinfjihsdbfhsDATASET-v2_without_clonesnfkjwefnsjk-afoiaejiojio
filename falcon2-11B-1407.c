//Falcon2-11B DATASET v1.0 Category: Intrusion detection system ; Style: complete
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <time.h>

// Constants
#define MAX_PACKET_SIZE 65536
#define PORT 8080
#define BACKLOG 5
#define BUFFER_SIZE 1024

// Global Variables
int serverSocketFD, clientSocketFD;
struct sockaddr_in serverAddr, clientAddr;
socklen_t clientAddrLen;
char buffer[BUFFER_SIZE];
int numBytesRead;

int main(int argc, char *argv[])
{
    if (argc!= 2) {
        printf("Usage: %s <IP Address>\n", argv[0]);
        return 1;
    }

    // Create a server socket
    serverSocketFD = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocketFD < 0) {
        perror("ERROR opening socket");
        return 1;
    }

    // Set up the server address structure
    bzero((char *)&serverAddr, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr(argv[1]);

    // Bind the socket to the server address
    if (bind(serverSocketFD, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("ERROR on binding");
        return 1;
    }

    // Listen for incoming connections
    listen(serverSocketFD, BACKLOG);

    printf("Server listening on %s:%d...\n", argv[1], PORT);

    // Accept a client connection
    clientSocketFD = accept(serverSocketFD, (struct sockaddr *)&clientAddr, &clientAddrLen);
    if (clientSocketFD < 0) {
        perror("ERROR on accept");
        return 1;
    }

    printf("Client connected from %s:%d\n", inet_ntoa(clientAddr.sin_addr), ntohs(clientAddr.sin_port));

    // Read data from the client
    while (1) {
        numBytesRead = recv(clientSocketFD, buffer, BUFFER_SIZE, 0);
        if (numBytesRead < 0) {
            perror("ERROR reading from client");
            return 1;
        }

        // Check for intrusion
        if (strstr(buffer, "XSS Attack")!= NULL) {
            printf("Intrusion detected! %s\n", buffer);
            close(clientSocketFD);
            return 0;
        }

        // Send data back to the client
        send(clientSocketFD, buffer, numBytesRead, 0);
    }

    close(clientSocketFD);
    close(serverSocketFD);
    return 0;
}