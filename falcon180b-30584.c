//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/select.h>
#include <sys/time.h>
#include <net/if.h>
#include <linux/if_packet.h>
#include <linux/if_ether.h>

#define BUF_SIZE 1024
#define MAX_CONNECTIONS 10
#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, maxfd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUF_SIZE];
    fd_set master, read_fds;
    int max_sd, sd;
    struct ifreq ifr;
    int s;
    char *dev = "eth0";
    int qos_enabled = 0;

    FD_ZERO(&master);
    FD_ZERO(&read_fds);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
    serv_addr.sin_port = htons(SERVER_PORT);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    FD_SET(sockfd, &master);
    max_sd = sockfd;

    while (1) {
        read_fds = master;
        if (select(max_sd + 1, &read_fds, NULL, NULL, NULL) < 0) {
            printf("Error selecting\n");
            exit(1);
        }

        for (sd = 0; sd <= max_sd; sd++) {
            if (FD_ISSET(sd, &read_fds)) {
                if (sd == sockfd) {
                    memset(buffer, 0, BUF_SIZE);
                    bzero(&cli_addr, sizeof(cli_addr));
                    socklen_t len = sizeof(cli_addr);
                    if (recvfrom(sockfd, buffer, BUF_SIZE, 0, (struct sockaddr *)&cli_addr, &len) < 0) {
                        printf("Error receiving data\n");
                        exit(1);
                    }
                    printf("Received data from server: %s\n", buffer);
                } else {
                    memset(buffer, 0, BUF_SIZE);
                    if (recv(sd, buffer, BUF_SIZE, 0) < 0) {
                        printf("Error receiving data\n");
                        exit(1);
                    }
                    printf("Received data from client: %s\n", buffer);
                }
            }
        }
    }

    close(sockfd);
    return 0;
}