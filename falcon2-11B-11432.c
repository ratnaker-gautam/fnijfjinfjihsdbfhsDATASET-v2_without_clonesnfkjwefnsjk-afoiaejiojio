//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 110
#define BUF_SIZE 1024
#define USERNAME "your_username"
#define PASSWORD "your_password"

int main() {
    int socketfd, n;
    struct sockaddr_in serveraddr;
    char buffer[BUF_SIZE];
    char* command;
    int done = 0;

    socketfd = socket(AF_INET, SOCK_STREAM, 0);
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(socketfd, (struct sockaddr*) &serveraddr, sizeof(serveraddr));

    printf("Username: ");
    fgets(buffer, BUF_SIZE, stdin);
    command = buffer;
    strcpy(buffer, "USER ");
    strcat(buffer, command);

    write(socketfd, buffer, strlen(buffer));
    read(socketfd, buffer, BUF_SIZE);
    printf("%s\n", buffer);

    printf("Password: ");
    fgets(buffer, BUF_SIZE, stdin);
    command = buffer;
    strcpy(buffer, "PASS ");
    strcat(buffer, command);

    write(socketfd, buffer, strlen(buffer));
    read(socketfd, buffer, BUF_SIZE);
    printf("%s\n", buffer);

    command = "LIST\r\n";
    write(socketfd, command, strlen(command));
    read(socketfd, buffer, BUF_SIZE);

    printf("Messages: %s\n", buffer);

    done = 1;
    while (!done) {
        command = "RETR ";
        strcat(command, buffer);
        write(socketfd, command, strlen(command));
        read(socketfd, buffer, BUF_SIZE);
        printf("%s\n", buffer);
        done = 1;
    }

    close(socketfd);
    return 0;
}