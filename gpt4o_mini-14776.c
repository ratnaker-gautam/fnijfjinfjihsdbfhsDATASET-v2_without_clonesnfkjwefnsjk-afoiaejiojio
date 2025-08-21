//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 21
#define BUFFER_SIZE 1024

void romanticConnection(int sock) {
    char buffer[BUFFER_SIZE];
    snprintf(buffer, sizeof(buffer), "Connecting to your heart...\n");
    write(sock, buffer, strlen(buffer));
}

void allureOfTheFiles(int sock) {
    char buffer[BUFFER_SIZE];
    
    // Retrieve the welcome message from the server
    read(sock, buffer, sizeof(buffer) - 1);
    printf("Server: %s\n", buffer);
    
    // Respond to the server’s charm
    snprintf(buffer, sizeof(buffer), "USER anonymous\r\n");
    write(sock, buffer, strlen(buffer));
    
    read(sock, buffer, sizeof(buffer) - 1);
    printf("Server: %s\n", buffer);
    
    // Responding with passion
    snprintf(buffer, sizeof(buffer), "PASS anonymous@\r\n");
    write(sock, buffer, strlen(buffer));
    
    read(sock, buffer, sizeof(buffer) - 1);
    printf("Server: %s\n", buffer);
}

void danceOfCommands(int sock) {
    char buffer[BUFFER_SIZE];
    
    // Sending a LIST command to enchant ourselves with the file list
    snprintf(buffer, sizeof(buffer), "LIST\r\n");
    write(sock, buffer, strlen(buffer));
    
    read(sock, buffer, sizeof(buffer) - 1);
    printf("Server: %s\n", buffer);
}

void sweetGoodbye(int sock) {
    char buffer[BUFFER_SIZE];
    
    // Saying goodbye with grace
    snprintf(buffer, sizeof(buffer), "QUIT\r\n");
    write(sock, buffer, strlen(buffer));
    
    read(sock, buffer, sizeof(buffer) - 1);
    printf("Server: %s\n", buffer);
}

int main() {
    int sock;
    struct sockaddr_in server_address;

    // The spark of connection begins here
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("The spark could not ignite the connection...");
        return 1;
    }

    // Setting the scene for our love story
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = inet_addr("127.0.0.1");
    
    // Entwining our fates together
    if (connect(sock, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("The connection was denied, like a love unrequited.");
        return 1;
    }

    romanticConnection(sock);
    
    allureOfTheFiles(sock);
    
    danceOfCommands(sock);
    
    sweetGoodbye(sock);
    
    // The end of our short yet sweet rendezvous
    close(sock);
    
    printf("We have kissed farewell, until we meet again...\n");
    
    return 0;
}