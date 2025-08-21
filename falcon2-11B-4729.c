//Falcon2-11B DATASET v1.0 Category: Smart home automation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <signal.h>
#include <ctype.h>
#include <time.h>

int main() {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    struct hostent *server;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(80);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    listen(sockfd, 5);

    while (1) {
        sockfd = accept(sockfd, (struct sockaddr *) NULL, NULL);

        printf("Client connected\n");

        char buffer[1024];
        bzero(buffer, 1024);

        while ((n = read(sockfd, buffer, 1024)) > 0) {
            buffer[n] = '\0';
            printf("Received: %s\n", buffer);
            if (strcmp(buffer, "GET /lights/all/on") == 0) {
                system("echo 'All lights turned on!' | mail -s 'Lights turned on!' my_email@example.com");
                strcat(buffer, "200 OK\r\n\r\n");
            } else if (strcmp(buffer, "GET /lights/all/off") == 0) {
                system("echo 'All lights turned off!' | mail -s 'Lights turned off!' my_email@example.com");
                strcat(buffer, "200 OK\r\n\r\n");
            } else if (strcmp(buffer, "GET /lights/1/on") == 0) {
                system("echo 'Light 1 turned on!' | mail -s 'Light 1 turned on!' my_email@example.com");
                strcat(buffer, "200 OK\r\n\r\n");
            } else if (strcmp(buffer, "GET /lights/1/off") == 0) {
                system("echo 'Light 1 turned off!' | mail -s 'Light 1 turned off!' my_email@example.com");
                strcat(buffer, "200 OK\r\n\r\n");
            } else {
                strcat(buffer, "404 Not Found\r\n\r\n");
            }
            write(sockfd, buffer, strlen(buffer));
        }
    }

    close(sockfd);
    return 0;
}