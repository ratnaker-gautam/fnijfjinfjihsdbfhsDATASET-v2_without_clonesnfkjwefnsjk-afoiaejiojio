//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

int main() {
    // Create socket and connect to server
    int sockfd, portno, newsockfd, addrlen;
    struct sockaddr_in serv_addr, cli_addr;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    portno = 21;
    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("192.168.1.100"); // Replace with server IP address
    serv_addr.sin_port = htons(portno);
    connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

    // Send username and password
    char username[50] = "ftpuser";
    char password[50] = "ftppassword";
    send(sockfd, username, strlen(username), 0);
    send(sockfd, "\r\n", 2, 0);
    send(sockfd, password, strlen(password), 0);
    send(sockfd, "\r\n", 2, 0);

    // Send FTP commands
    char command[100] = "USER anonymous";
    send(sockfd, command, strlen(command), 0);
    send(sockfd, "\r\n", 2, 0);
    char response[100];
    recv(sockfd, response, 100, 0);
    printf("USER response: %s\n", response);

    command[0] = 'P';
    command[1] = 'A';
    command[2] = 'S';
    command[3] = 'S';
    command[4] = '\0';
    send(sockfd, command, strlen(command), 0);
    send(sockfd, "\r\n", 2, 0);
    recv(sockfd, response, 100, 0);
    printf("PASV response: %s\n", response);

    // Download file
    char filename[] = "test.txt";
    char buffer[1024];
    FILE *file = fopen(filename, "wb");
    printf("Starting download...\n");
    while (fgets(buffer, sizeof(buffer), stdin)!= NULL) {
        send(sockfd, buffer, strlen(buffer), 0);
        memset(buffer, 0, sizeof(buffer));
        if (strcmp(buffer, "226 Transfer complete.") == 0) {
            printf("Download complete.\n");
            break;
        }
    }
    fclose(file);

    // Disconnect from server
    char quit[50] = "QUIT";
    send(sockfd, quit, strlen(quit), 0);
    send(sockfd, "\r\n", 2, 0);
    recv(sockfd, response, 100, 0);
    printf("Quit response: %s\n", response);
    close(sockfd);

    return 0;
}