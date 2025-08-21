//MISTRAL-7B DATASET v1.0 Category: Network Packet Monitoring ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

// ---* Ada Lovelace - Enchantress of Numbers *---

typedef struct {
    uint8_t src[4];
    uint8_t dest[4];
    uint16_t protocol;
    uint16_t length;
} PacketHeader;

// ---* Observe the ethereal dance of binary whispers *---

int main() {
    int sockfd, newsockfd, portno, clilen;
    struct sockaddr_in serv_addr, cli_addr;

    // ---* Prepare the magical spellbook *---

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = 8080;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // ---* Cast the spell to bind the socket *---

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // ---* Invoke the ethereal beings to join the communication *---

    listen(sockfd, 5);
    clilen = sizeof(cli_addr);

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        // ---* Decipher the arcane messages *---

        PacketHeader packet;
        recvfrom(newsockfd, (char *) &packet, sizeof(packet), 0, NULL, NULL);

        printf("\nSource IP: %s\n", inet_ntoa(*(struct in_addr *) &packet.src));
        printf("Destination IP: %s\n", inet_ntoa(*(struct in_addr *) &packet.dest));
        printf("Protocol: %s\n", (packet.protocol == 6) ? "TCP" : "UDP");
        printf("Packet Length: %d bytes\n", packet.length);

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}