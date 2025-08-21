//Falcon2-11B DATASET v1.0 Category: Network Topology Mapper ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024
#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 8080

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[MAX_BUFFER_SIZE];
    char hostname[MAX_BUFFER_SIZE];
    char* hosts_list[] = { "192.168.1.1", "192.168.1.2", "192.168.1.3" };

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        return -1;
    }

    bzero((char*)&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        return -1;
    }

    for (int i = 0; i < 3; i++) {
        bzero(hostname, MAX_BUFFER_SIZE);
        snprintf(hostname, MAX_BUFFER_SIZE, "%s", hosts_list[i]);
        if (inet_pton(AF_INET, hostname, &serv_addr.sin_addr) <= 0) {
            fprintf(stderr, "ERROR: Invalid hostname %s\n", hostname);
            continue;
        }

        if (send(sockfd, hostname, strlen(hostname), 0) < 0) {
            perror("ERROR sending data");
            return -1;
        }

        bzero(buffer, MAX_BUFFER_SIZE);
        n = recv(sockfd, buffer, MAX_BUFFER_SIZE, 0);
        if (n < 0) {
            perror("ERROR receiving data");
            return -1;
        }

        printf("%s %s\n", hostname, buffer);
    }

    close(sockfd);
    return 0;
}