//MISTRAL-7B DATASET v1.0 Category: Smart home light control ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>

#define API_URL "http://smart-home.api:8080"
#define BUFFER_SIZE 1024

void send_request(char *room, char *state) {
    int sockfd, portno, len;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE];
    char request[BUFFER_SIZE];

    memset(buffer, 0, BUFFER_SIZE);
    memset(request, 0, BUFFER_SIZE);

    portno = 80;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);

    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        perror("ERROR converting IP to bytes");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    snprintf(request, BUFFER_SIZE, "%s/%s/%s\r\n", API_URL, room, state);
    send(sockfd, request, strlen(request), 0);

    len = recv(sockfd, buffer, BUFFER_SIZE, 0);
    if (len < 0) {
        perror("ERROR reading from socket");
        exit(1);
    }

    printf("%s\n", buffer);
    close(sockfd);
}

int main() {
    char room[10] = "kitchen";
    char state[5] = "on";

    send_request(room, state);

    sleep(5);

    strcpy(state, "off");
    send_request(room, state);

    return 0;
}