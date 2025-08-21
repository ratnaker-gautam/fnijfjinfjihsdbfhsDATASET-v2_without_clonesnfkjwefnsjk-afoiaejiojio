//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <netdb.h>

#define PORT 8080
#define MAX_BUFFER_SIZE 1024

void send_command(int sockfd, char *command) {
    int bytes_written;
    char buffer[MAX_BUFFER_SIZE];
    sprintf(buffer, "%s\n", command);
    bytes_written = write(sockfd, buffer, strlen(buffer));
    if (bytes_written < 0) {
        perror("write error");
    }
}

int main(int argc, char *argv[]) {
    int sockfd, portno, clilen;
    struct sockaddr_in serv_addr;
    char buffer[MAX_BUFFER_SIZE];

    if (argc!= 2) {
        fprintf(stderr, "usage: %s <server_ip>\n", argv[0]);
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    portno = htons(PORT);
    serv_addr.sin_port = portno;

    bzero((char *) &serv_addr.sin_addr, sizeof(serv_addr.sin_addr));
    serv_addr.sin_addr.s_addr = inet_addr(argv[1]);

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect failed");
        exit(1);
    }

    printf("Connected to server\n");

    while (1) {
        bzero(buffer, MAX_BUFFER_SIZE);
        printf("Enter command: ");
        fgets(buffer, MAX_BUFFER_SIZE, stdin);
        buffer[strcspn(buffer, "\n")] = '\0';

        send_command(sockfd, buffer);
        printf("Sent: %s\n", buffer);
        printf("Response: ");
        fgets(buffer, MAX_BUFFER_SIZE, stdin);
        buffer[strcspn(buffer, "\n")] = '\0';
        printf("%s\n", buffer);
    }

    return 0;
}