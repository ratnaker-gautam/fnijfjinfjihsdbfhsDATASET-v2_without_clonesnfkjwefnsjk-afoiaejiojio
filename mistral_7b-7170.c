//MISTRAL-7B DATASET v1.0 Category: Port Scanner ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define BANNER "The Port Whisperer\nA gentle breeze of open ports\n\n"
#define BUFFER_SIZE 1024
#define PORT_START 1
#define PORT_END 65535

int main(int argc, char **argv) {
    int sockfd, portno, scanned_ports = 0;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE];
    char port_str[10];

    puts(BANNER);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    for (portno = PORT_START; portno <= PORT_END; portno++) {
        memset(&serv_addr, 0, sizeof(serv_addr));
        serv_addr.sin_family = AF_INET;
        serv_addr.sin_port = htons(portno);
        inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

        if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
            continue;
        }

        sprintf(port_str, "%d", portno);
        printf("Scanning port %s...\n", port_str);
        send(sockfd, "KNOCK\nKNOCK\nKNOCK\n", strlen("KNOCK\nKNOCK\nKNOCK\n"), 0);

        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(sockfd, buffer, BUFFER_SIZE, 0);

        if (bytes_received > 0) {
            if (strstr(buffer, "Hello") != NULL) {
                printf("Port %d is open.\n", portno);
                scanned_ports++;
            }
        }

        close(sockfd);
    }

    printf("%sScanned %d ports.%s\n", BANNER, scanned_ports, BANNER);
    close(sockfd);
    return 0;
}