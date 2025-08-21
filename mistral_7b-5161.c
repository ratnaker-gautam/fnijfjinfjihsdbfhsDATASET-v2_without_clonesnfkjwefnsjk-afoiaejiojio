//MISTRAL-7B DATASET v1.0 Category: Network Packet Monitoring ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define BUF_SIZE 1024
#define PORT 8080

char *prog = "packmon";
char *usage = "Usage: %s <interface>\n";

void die(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, clilen;
    char buffer[BUF_SIZE];
    struct sockaddr_in serv_addr, cli_addr;

    if (argc != 2) {
        fprintf(stderr, usage, prog);
        exit(1);
    }

    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0)
        die("socket: CANNOT OPEN SOCKET");

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        die("bind: CANNOT BIND");

    fprintf(stderr, "Listening on port %d...\n", PORT);

    while (1) {
        clilen = sizeof(cli_addr);
        if ((newsockfd = recvfrom(sockfd, buffer, BUF_SIZE, 0, (struct sockaddr *)&cli_addr, &clilen)) < 0)
            die("recvfrom: CANNOT RECEIVE FROM SOCKET");

        fprintf(stderr, "Received packet from %s:%d\n",
                inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        // Print packet header and payload in a creative way
        printf("%s: Intergalactic Packet Received!\n", prog);
        printf("Origin: %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));
        printf("Payload: ");

        for (int i = 0; i < newsockfd; i++) {
            putchar(isprint(buffer[i]) ? buffer[i] : '.');
            if ((i + 1) % 16 == 0)
                printf("\n%02x ", buffer[i] & 0xff);
        }

        printf("\n");

        sendto(sockfd, "ACK", 3, 0, (struct sockaddr *)&cli_addr, clilen);
    }

    close(sockfd);
    return 0;
}