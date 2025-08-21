//Falcon-180B DATASET v1.0 Category: Password management ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define BUFFER_SIZE 1024

// Function to remove new line character from string
void removeNewLine(char* str)
{
    if(str[strlen(str)-1] == '\n')
    {
        str[strlen(str)-1] = '\0';
    }
}

// Function to write data to client
void* writeToClient(void* clientSock)
{
    char buffer[BUFFER_SIZE];
    int bytesRead;
    while(1)
    {
        bzero(buffer, BUFFER_SIZE);
        bytesRead = read(*((int*)clientSock), buffer, BUFFER_SIZE);
        if(bytesRead <= 0)
        {
            printf("Client disconnected\n");
            close(*((int*)clientSock));
            pthread_exit(NULL);
        }
        removeNewLine(buffer);
        printf("Message from client: %s\n", buffer);
    }
}

// Function to handle client connections
void* handleClient(void* sock)
{
    int clientSock;
    while(1)
    {
        clientSock = accept(*((int*)sock), NULL, NULL);
        printf("Client connected\n");
        pthread_t threadId;
        pthread_create(&threadId, NULL, writeToClient, &clientSock);
    }
}

// Function to start server
void startServer(int port)
{
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if(sock == -1)
    {
        printf("Error creating socket\n");
        exit(1);
    }
    struct sockaddr_in serverAddr;
    bzero(&serverAddr, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    if(bind(sock, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == -1)
    {
        printf("Error binding socket\n");
        exit(1);
    }
    if(listen(sock, 10) == -1)
    {
        printf("Error listening on socket\n");
        exit(1);
    }
    printf("Server started on port %d\n", port);
    pthread_t threadId;
    pthread_create(&threadId, NULL, handleClient, &sock);
    pthread_join(threadId, NULL);
}

int main()
{
    startServer(8080);
    return 0;
}