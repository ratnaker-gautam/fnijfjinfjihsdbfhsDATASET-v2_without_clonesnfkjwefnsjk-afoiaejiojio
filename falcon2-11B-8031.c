//Falcon2-11B DATASET v1.0 Category: Port Scanner ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <target_ip>\n", argv[0]);
        return 1;
    }
    
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Failed to create socket\n");
        return 1;
    }
    
    struct sockaddr_in servaddr;
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(0);
    servaddr.sin_addr.s_addr = inet_addr(argv[1]);
    
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        printf("Failed to connect to %s\n", argv[1]);
        return 1;
    }
    
    int port = 1;
    while (port <= 65535) {
        int yes = 1;
        if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(int)) < 0) {
            printf("Failed to set socket options\n");
            return 1;
        }
        
        socklen_t optlen = sizeof(servaddr);
        if (getsockname(sockfd, (struct sockaddr *)&servaddr, &optlen) < 0) {
            printf("Failed to get socket name\n");
            return 1;
        }
        
        if (port == servaddr.sin_port) {
            printf("Port %d is open\n", port);
            break;
        }
        
        port++;
    }
    
    close(sockfd);
    return 0;
}