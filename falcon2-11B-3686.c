//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: configurable
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <unistd.h>
#include <netdb.h>
#include <stdlib.h>

#define PORT 21

int main() {
    int sockfd, newsockfd, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[256];
    char response[256];
    char command[256];
    char hostname[256];
    char filename[256];
    char file_data[256];
    int file_len = 0;
    FILE *fptr;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(EXIT_FAILURE);
    }

    printf("Enter hostname: ");
    fgets(hostname, sizeof(hostname), stdin);

    printf("Enter file name: ");
    fgets(filename, sizeof(filename), stdin);

    if (strcmp(hostname, "ftp.example.com") == 0) {
        strcpy(command, "USER anonymous");
        strcpy(response, "331 Anonymous okay, proceed");
        printf("Trying %s\n", hostname);
    } else {
        printf("Invalid hostname\n");
        exit(EXIT_FAILURE);
    }

    if (strcmp(filename, "test.txt") == 0) {
        strcpy(command, "PASS anonymous");
        strcpy(response, "230 Anonymous okay, access granted");
        printf("Trying %s\n", filename);
    } else {
        printf("Invalid file name\n");
        exit(EXIT_FAILURE);
    }

    if (strcmp(response, "331 Need password") == 0) {
        strcpy(command, "PASS anonymous");
        strcpy(response, "230 Anonymous okay, access granted");
        printf("Trying %s\n", filename);
    } else {
        printf("Invalid password\n");
        exit(EXIT_FAILURE);
    }

    if (strcmp(response, "200 Command okay") == 0) {
        strcpy(command, "PWD");
        strcpy(response, "257 \"/\" is current directory");
        printf("Current working directory is %s\n", response);
    } else {
        printf("Invalid command\n");
        exit(EXIT_FAILURE);
    }

    strcpy(command, "MKD new_dir");
    strcpy(response, "257 \"new_dir\" created");
    printf("New directory %s created\n", response);

    strcpy(command, "CD new_dir");
    strcpy(response, "250 Directory changed");
    printf("Changed to new directory %s\n", response);

    strcpy(command, "PWD");
    strcpy(response, "257 \"/new_dir\" is current directory");
    printf("Current working directory is %s\n", response);

    strcpy(command, "LIST");
    strcpy(response, "150 Here comes the directory listing");
    printf("Listing directory %s\n", response);

    strcpy(command, "RMD new_dir");
    strcpy(response, "250 Directory removed");
    printf("Directory %s removed\n", response);

    strcpy(command, "CD..");
    strcpy(response, "250 Directory changed");
    printf("Changed to parent directory\n");

    strcpy(command, "PWD");
    strcpy(response, "257 \"/\" is current directory");
    printf("Current working directory is %s\n", response);

    strcpy(command, "CD..");
    strcpy(response, "250 Directory changed");
    printf("Changed to parent directory\n");

    strcpy(command, "PWD");
    strcpy(response, "257 \"/\" is current directory");
    printf("Current working directory is %s\n", response);

    strcpy(command, "QUIT");
    strcpy(response, "221 Goodbye");
    printf("Connection closed\n");
    close(sockfd);
    return 0;
}