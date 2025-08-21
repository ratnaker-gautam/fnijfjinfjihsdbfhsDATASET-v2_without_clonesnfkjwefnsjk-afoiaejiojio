//Falcon2-11B DATASET v1.0 Category: Email Client ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>

#define PORT "25"
#define SERVER "smtp.gmail.com"
#define MAX_MESSAGE_LENGTH 1024
#define MAX_NUM_MESSAGES 1000

void printMessage(char *message) {
    printf("You got a new message! \n");
    printf("Message: %s \n", message);
}

int main() {
    int socketFD, numMessages;
    struct sockaddr_in serverAddr;
    struct hostent *server;
    char message[MAX_MESSAGE_LENGTH];
    char *msgBuf = "HELO";

    if ((socketFD = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("ERROR opening socket");
        return 1;
    }

    bzero((char *) &serverAddr, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(atoi(PORT));

    if (inet_pton(AF_INET, SERVER, &serverAddr.sin_addr) <= 0) {
        printf("ERROR converting server address");
        return 1;
    }

    if (connect(socketFD, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0) {
        printf("ERROR connecting to server");
        return 1;
    }

    printf("Connected to server %s\n", SERVER);

    for (numMessages = 0; numMessages < MAX_NUM_MESSAGES; numMessages++) {
        if (send(socketFD, msgBuf, strlen(msgBuf), 0) < 0) {
            printf("ERROR sending HELO message");
            return 1;
        }

        if (recv(socketFD, message, MAX_MESSAGE_LENGTH, 0) < 0) {
            printf("ERROR receiving message");
            return 1;
        }

        printMessage(message);
    }

    return 0;
}