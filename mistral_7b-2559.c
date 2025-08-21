//MISTRAL-7B DATASET v1.0 Category: Port Scanner ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_MIN 1
#define PORT_MAX 65535
#define BUF_SIZE 1024

typedef struct {
    int port;
    char status;
} port_check;

char *domain = "127.0.0.1";

void banner(void) {
    printf("\n\n");
    printf("-----------------------------------------------------\n");
    printf("|         The Portly Knight's Port Scanner          |\n");
    printf("|                                                   |\n");
    printf("|     Scouring the realm for open ports, bravely!      |\n");
    printf("|                                                   |\n");
    printf("-----------------------------------------------------\n");
}

int main(int argc, char **argv) {
    banner();

    int sockfd, portno, ret;
    struct sockaddr_in serv_addr;
    struct hostent *server;

    port_check *ports = calloc(PORT_MAX, sizeof(port_check));

    if (ports == NULL) {
        perror("Error allocating memory for ports array");
        return 1;
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        free(ports);
        return 1;
    }

    for (portno = PORT_MIN; portno <= PORT_MAX; portno++) {
        serv_addr.sin_family = AF_INET;
        serv_addr.sin_port = htons(portno);
        serv_addr.sin_addr.s_addr = inet_addr(domain);

        ret = connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr));

        if (ret < 0) {
            ports[portno-1].status = 'X';
            continue;
        }

        ports[portno-1].status = 'O';
        close(sockfd);

        printf("Port %d: %c - OPEN\n", portno, ports[portno-1].status);
    }

    free(ports);
    close(sockfd);

    return 0;
}