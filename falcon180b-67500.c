//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 110
#define BUFFER_SIZE 1024

char *username = "your_username";
char *password = "your_password";

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in serv_addr;
    char send_data[BUFFER_SIZE];
    char recv_data[BUFFER_SIZE];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Error opening socket\n");
        exit(0);
    }

    memset(&serv_addr, '0', sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("pop.gmail.com");
    serv_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(0);
    }

    sprintf(send_data, "USER %s\r\n", username);
    write(sockfd, send_data, strlen(send_data));

    bzero(recv_data, BUFFER_SIZE);
    n = read(sockfd, recv_data, BUFFER_SIZE);
    recv_data[n] = '\0';

    printf("Server response: %s", recv_data);

    sprintf(send_data, "PASS %s\r\n", password);
    write(sockfd, send_data, strlen(send_data));

    bzero(recv_data, BUFFER_SIZE);
    n = read(sockfd, recv_data, BUFFER_SIZE);
    recv_data[n] = '\0';

    printf("Server response: %s", recv_data);

    close(sockfd);

    return 0;
}