//Falcon2-11B DATASET v1.0 Category: Website Uptime Monitor ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_RESPONSE_SIZE 512

int checkWebsiteUptime(const char* website) {
    struct sockaddr_in server;
    int sockfd, portno, n;
    char response[MAX_RESPONSE_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(80);
    server.sin_addr.s_addr = inet_addr(website);

    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("ERROR connecting");
        return 1;
    }

    n = recv(sockfd, response, MAX_RESPONSE_SIZE, 0);
    if (n < 0) {
        perror("ERROR receiving response");
        return 1;
    }

    if (strstr(response, "200 OK")!= NULL) {
        printf("Website %s is up\n", website);
        return 0;
    } else {
        printf("Website %s is down\n", website);
        return 1;
    }
}

int main() {
    const char* website = "www.example.com";
    int status = checkWebsiteUptime(website);
    if (status == 0) {
        printf("Website %s is up\n", website);
    } else {
        printf("Website %s is down\n", website);
    }
    return 0;
}