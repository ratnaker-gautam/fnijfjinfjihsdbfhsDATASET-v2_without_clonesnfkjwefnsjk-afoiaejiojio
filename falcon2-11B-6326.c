//Falcon2-11B DATASET v1.0 Category: Smart home light control ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in servaddr, cliaddr;
    int opt = 1;
    char buffer[1024];
    
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <ip_address>\n", argv[0]);
        exit(1);
    }
    
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(1);
    }
    
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr(argv[1]);
    servaddr.sin_port = htons(8888);
    
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }
    
    while (1) {
        n = read(sockfd, buffer, sizeof(buffer));
        if (n < 0) {
            perror("ERROR reading from socket");
            exit(1);
        }
        
        if (strcmp(buffer, "on") == 0) {
            printf("Turning on the lights...\n");
            write(sockfd, "ok", 3);
        } else if (strcmp(buffer, "off") == 0) {
            printf("Turning off the lights...\n");
            write(sockfd, "ok", 3);
        } else if (strcmp(buffer, "bright") == 0) {
            printf("Increasing brightness...\n");
            write(sockfd, "ok", 3);
        } else if (strcmp(buffer, "dim") == 0) {
            printf("Decreasing brightness...\n");
            write(sockfd, "ok", 3);
        } else {
            printf("Unknown command: %s\n", buffer);
        }
    }
    
    return 0;
}