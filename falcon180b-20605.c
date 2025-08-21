//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno;
    char buffer[1024];
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    int addrlen = sizeof(cli_addr);

    //Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(0);
    }

    //Set options on the socket
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    //Connect to the server
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_addr.sin_port = htons(21);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(0);
    }

    //Login to the server
    send(sockfd, "USER anonymous\r\n", strlen("USER anonymous\r\n"), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);

    //Change to the desired directory
    send(sockfd, "CWD /public_html\r\n", strlen("CWD /public_html\r\n"), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);

    //List the files in the directory
    send(sockfd, "LIST\r\n", strlen("LIST\r\n"), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);

    //Download a file from the server
    send(sockfd, "RETR file.txt\r\n", strlen("RETR file.txt\r\n"), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);

    //Close the socket
    close(sockfd);

    return 0;
}