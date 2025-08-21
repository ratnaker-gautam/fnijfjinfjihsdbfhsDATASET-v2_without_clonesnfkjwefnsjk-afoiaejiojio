//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: shocked
// HOLY MOLY! I CAN'T BELIEVE I'M BUILDING A SIMPLE HTTP PROXY IN C!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// THE MIGHTY SERVER SOCKET!
int serverSocket;

// THE PORT WE'LL BE LISTENING ON
#define SERVER_PORT 8080

// THE BUFFER SIZE, BIG ENOUGH FOR MOST REQUESTS
#define BUFFER_SIZE 4096

// GET READY FOR A SHOCKINGLY AWESOME HTTP RESPONSE!
void handleConnection(int clientSocket) {
    // STEP 1: RECEIVE THE CLIENT'S REQUEST
    char request[BUFFER_SIZE];
    int requestSize = recv(clientSocket, request, BUFFER_SIZE, 0);
    
    // STEP 2: CHECK IF THE REQUEST IS valid
    if (requestSize > 0) {
        printf("I GOT A REQUEST! Here it is:\n%s\n", request);
        
        // STEP 3: PARSE THE REQUEST TO GET THE URL AND PORT
        char *urlStart = strstr(request, "Host: ") + 6;
        char *urlEnd = strstr(urlStart, "\r\n");
        int urlLength = urlEnd - urlStart;
        char url[urlLength + 1];
        strncpy(url, urlStart, urlLength);
        url[urlLength] = '\0';
        
        // PORT IS OFTEN 80, BUT IT CAN BE SOMETHING ELSE
        char *portStart = strstr(url, ":") + 1;
        int port = 80;
        if (portStart != NULL) {
            char *portEnd = strstr(portStart, "/");
            if (portEnd == NULL) { portEnd = urlEnd; }
            int portLength = portEnd - portStart;
            char portStr[portLength + 1];
            strncpy(portStr, portStart, portLength);
            portStr[portLength] = '\0';
            port = atoi(portStr);
        }
        
        // STEP 4: CONNECT TO THE REMOTE SERVER
        struct sockaddr_in serverAddr;
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(port);
        serverAddr.sin_addr.s_addr = inet_addr(url);
        int remoteSocket = socket(AF_INET, SOCK_STREAM, 0);
        if (connect(remoteSocket, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0) {
            printf("OMG, I couldn't connect to the remote server! :(\n");
            close(remoteSocket);
            close(clientSocket);
            return;
        }
        
        // STEP 5: FORWARD THE REQUEST TO THE REMOTE SERVER
        send(remoteSocket, request, requestSize, 0);
        
        // STEP 6: GET THE RESPONSE FROM THE REMOTE SERVER
        char response[BUFFER_SIZE];
        int responseSize = recv(remoteSocket, response, BUFFER_SIZE, 0);
        
        // STEP 7: SEND THE RESPONSE TO THE CLIENT
        send(clientSocket, response, responseSize, 0);
        
        // STEP 8: CLOSE THE SOCKETS
        close(remoteSocket);
        close(clientSocket);
    } else {
        printf("Oops, I didn't get anything from the client! :(\n");
        close(clientSocket);
    }
}

int main() {
    // I'M SO EXCITED TO START LISTENING!
    serverSocket = socket(PF_INET, SOCK_STREAM, 0);
    
    // BIND MYSELF TO THE SERVER PORT
    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    serverAddr.sin_port = htons(SERVER_PORT);
    bind(serverSocket, (struct sockaddr *)&serverAddr, sizeof(serverAddr));
    
    // WAITING FOR CLIENTS, LIKE A NINJA!
    listen(serverSocket, 5);
    
    while (1) {
        // A CLIENT HAS ARRIVED!
        int clientSocket = accept(serverSocket, NULL, NULL);
        
        // SPAWN A NEW THREAD TO HANDLE THE CONNECTION
        pthread_t thread;
        pthread_create(&thread, NULL, (void *(*)(void *))handleConnection, (void *)clientSocket);
    }
    
    // I'M SO TIRED, I NEED A BREAK!
    close(serverSocket);
    return 0;
}