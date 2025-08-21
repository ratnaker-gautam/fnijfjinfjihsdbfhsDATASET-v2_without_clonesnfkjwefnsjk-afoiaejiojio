//Falcon2-11B DATASET v1.0 Category: Website Uptime Monitor ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 80

int check_status(char* website) {
    int sockfd, numbytes;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error: Could not create socket\n");
        return -1;
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, website, &serv_addr.sin_addr) <= 0) {
        printf("Error: Invalid website address\n");
        return -1;
    }

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error: Connection failed\n");
        return -1;
    }

    numbytes = read(sockfd, buffer, sizeof(buffer));
    if (numbytes < 0) {
        printf("Error: Could not read from socket\n");
        return -1;
    }

    printf("Website status: %s\n", buffer);
    return 0;
}

int main() {
    char website[256], *endptr;
    int freq = 5;

    printf("Enter the website address to monitor: ");
    fgets(website, sizeof(website), stdin);
    website[strcspn(website, "\n")] = '\0';

    endptr = strchr(website, ':');
    if (endptr!= NULL) {
        *endptr = '\0';
    }

    printf("Enter the monitoring frequency (in seconds): ");
    freq = atoi(website);

    while (1) {
        check_status(website);
        sleep(freq);
    }

    return 0;
}