//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define SERVER "localhost"
#define PORT 110

int main(int argc, char *argv[])
{
    int client_socket;
    int server_socket;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char username[50];
    char password[50];

    printf("POP3 Client\n");

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        printf("Error creating socket\n");
        exit(0);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);

    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        printf("Error connecting to server\n");
        exit(0);
    }

    printf("Connected to server\n");

    if (recv(server_socket, buffer, BUFFER_SIZE, 0) == 0)
    {
        printf("Error receiving server response\n");
        exit(0);
    }

    printf("Server response: %s", buffer);

    if (strstr(buffer, "+OK"))
    {
        printf("Authenticating...\n");

        strcat(buffer, " USER ");
        strcat(buffer, username);
        strcat(buffer, "\r\n");

        send(server_socket, buffer, strlen(buffer), 0);

        if (recv(server_socket, buffer, BUFFER_SIZE, 0) == 0)
        {
            printf("Error receiving server response\n");
            exit(0);
        }

        printf("Server response: %s", buffer);

        strcat(buffer, " PASS ");
        strcat(buffer, password);
        strcat(buffer, "\r\n");

        send(server_socket, buffer, strlen(buffer), 0);

        if (recv(server_socket, buffer, BUFFER_SIZE, 0) == 0)
        {
            printf("Error receiving server response\n");
            exit(0);
        }

        printf("Server response: %s", buffer);
    }

    if (strstr(buffer, "+OK"))
    {
        printf("Authenticated successfully!\n");
    }
    else
    {
        printf("Authentication failed\n");
    }

    close(server_socket);

    return 0;
}