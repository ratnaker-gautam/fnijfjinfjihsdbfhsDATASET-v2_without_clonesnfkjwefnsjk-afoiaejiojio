//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: curious
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>

int main() {
    int sockfd, portno, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    char buf[256];
    char command[256];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    portno = 21; // FTP server port
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("192.168.1.1"); // Replace with your server's IP address
    serv_addr.sin_port = htons(portno);

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    printf("Connected to FTP server.\n");

    while (1) {
        printf("Enter a command: ");
        fgets(command, sizeof(command), stdin); // Read command from user

        if (strncmp(command, "quit", 4) == 0) {
            break;
        }

        if (send(sockfd, command, strlen(command), 0) < 0) {
            perror("ERROR sending command");
            exit(1);
        }

        if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
            perror("ERROR receiving data");
            exit(1);
        }

        printf("%s\n", buf); // Print server's response to the user
    }

    close(sockfd);

    return 0;
}