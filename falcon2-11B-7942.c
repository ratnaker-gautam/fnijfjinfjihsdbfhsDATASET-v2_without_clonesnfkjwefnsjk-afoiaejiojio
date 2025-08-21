//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: Donald Knuth
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 21

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char buffer[1024], line[1024], command[1024];
    int len;

    // Socket creation
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1)
        error("ERROR opening socket");

    // Socket binding
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0)
        error("ERROR, could not resolve address");
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1)
        error("ERROR connecting");

    // Sending the command
    printf("Username: ");
    fgets(line, sizeof(line), stdin);
    strcpy(command, "USER ");
    strcat(command, line);
    printf("Password: ");
    fgets(line, sizeof(line), stdin);
    strcat(command, "PASS ");
    strcat(command, line);
    strcat(command, "\r\n");
    if (send(sockfd, command, strlen(command), 0) < 0)
        error("ERROR sending command");

    // Sending the list of files
    printf("Enter directory: ");
    fgets(line, sizeof(line), stdin);
    strcat(command, "CD ");
    strcat(command, line);
    strcat(command, "\r\n");
    if (send(sockfd, command, strlen(command), 0) < 0)
        error("ERROR sending command");

    printf("Enter file name: ");
    fgets(line, sizeof(line), stdin);
    strcat(command, "RETR ");
    strcat(command, line);
    strcat(command, "\r\n");
    if (send(sockfd, command, strlen(command), 0) < 0)
        error("ERROR sending command");

    // Receiving the response
    if ((n = recv(sockfd, buffer, sizeof(buffer), 0)) <= 0)
        error("ERROR receiving data");
    if (n > 0) {
        printf("Response: %s\n", buffer);
    } else {
        printf("ERROR receiving data");
    }

    close(sockfd);

    return 0;
}