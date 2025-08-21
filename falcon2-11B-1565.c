//Falcon2-11B DATASET v1.0 Category: Smart home light control ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <math.h>
#include <time.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    struct sockaddr_in cli_addr;
    int yes = 1;
    char buf[100];
    char msg[100];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(10000);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 3);
    while (1) {
        if ((n = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &portno)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }
        if (n == 0)
            continue;

        printf("Connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));
        while (1) {
            if ((n = read(sockfd, buf, 100)) < 0) {
                perror("read failed");
                exit(EXIT_FAILURE);
            }
            sscanf(buf, "%s %s %d", msg, msg, &n);
            if (strcmp(msg, "on") == 0) {
                printf("Turning on light at %s\n", msg);
                system("sudo systemctl start light_service.service");
                sleep(n);
                system("sudo systemctl stop light_service.service");
            } else if (strcmp(msg, "off") == 0) {
                printf("Turning off light at %s\n", msg);
                system("sudo systemctl stop light_service.service");
                sleep(n);
                system("sudo systemctl start light_service.service");
            } else if (strcmp(msg, "brightness") == 0) {
                printf("Adjusting brightness at %s to %d\n", msg, n);
                system("sudo systemctl stop light_service.service");
                sleep(n);
                system("sudo systemctl start light_service.service");
            } else {
                printf("Unknown command %s\n", msg);
            }
        }
    }
    return 0;
}