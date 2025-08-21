//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <getopt.h>

struct hostent *host;
struct sockaddr_in server;
int sockfd;

void die(const char *s)
{
    perror(s);
    exit(1);
}

int main(int argc, char *argv[])
{
    int port = 0;
    int opt = 0;
    char *ip = NULL;
    int res;
    char buffer[1024];

    while ((opt = getopt(argc, argv, "i:p:"))!= -1) {
        switch (opt) {
            case 'i':
                ip = optarg;
                break;
            case 'p':
                port = atoi(optarg);
                break;
            default:
                die("Invalid option");
        }
    }

    if (ip == NULL || port == 0) {
        die("Invalid arguments");
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        die("socket failed");
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    server.sin_addr.s_addr = inet_addr(ip);

    res = connect(sockfd, (struct sockaddr *)&server, sizeof(server));

    if (res == -1) {
        if (errno == ECONNREFUSED) {
            printf("Connection refused\n");
        } else {
            die("connect failed");
        }
    }

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        res = recv(sockfd, buffer, sizeof(buffer), 0);

        if (res <= 0) {
            break;
        }

        printf("%s", buffer);
    }

    close(sockfd);

    return 0;
}