//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <errno.h>

#define PORT 21
#define MAX_FILE_NAME_LENGTH 256
#define MAX_RESPONSE_LENGTH 1024
#define BUF_SIZE 1024

int main(int argc, char *argv[])
{
    // create socket
    int sockfd;
    struct sockaddr_in servaddr;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(1);
    }

    // set up server address
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // connect to server
    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("connect failed");
        exit(1);
    }

    // send command
    char command[BUF_SIZE];
    sprintf(command, "USER anonymous\r\n");
    write(sockfd, command, strlen(command));

    sprintf(command, "PASS anonymous\r\n");
    write(sockfd, command, strlen(command));

    sprintf(command, "SYST\r\n");
    write(sockfd, command, strlen(command));

    sprintf(command, "PWD\r\n");
    write(sockfd, command, strlen(command));

    // receive response
    char response[BUF_SIZE];
    if (read(sockfd, response, BUF_SIZE) < 0) {
        perror("read failed");
        exit(1);
    }

    printf("Response: %s\n", response);

    // list files
    char filename[MAX_FILE_NAME_LENGTH];
    int i;
    for (i = 0; i < 20; i++) {
        sprintf(command, "NLST %s\r\n", filename);
        write(sockfd, command, strlen(command));

        if (read(sockfd, response, BUF_SIZE) < 0) {
            perror("read failed");
            exit(1);
        }

        printf("Response: %s\n", response);
    }

    // download file
    sprintf(command, "RETR %s\r\n", filename);
    write(sockfd, command, strlen(command));

    if (read(sockfd, response, BUF_SIZE) < 0) {
        perror("read failed");
        exit(1);
    }

    printf("Response: %s\n", response);

    // close socket
    close(sockfd);

    return 0;
}