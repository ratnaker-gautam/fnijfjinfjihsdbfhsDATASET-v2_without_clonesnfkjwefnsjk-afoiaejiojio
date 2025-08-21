//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

struct rule {
    unsigned int src_ip;
    unsigned short src_port;
    unsigned int dst_ip;
    unsigned short dst_port;
    int action;
};

int main() {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    char buffer[256];
    struct rule rules[] = {
        {0x0a010101, 80, 0x0b010101, 0, 1},
        {0x0c010101, 443, 0x0d010101, 0, 2},
        {0x0e010101, 22, 0x0f010101, 0, 3},
        {0x10010101, 53, 0x11010101, 0, 4},
    };
    int num_rules = sizeof(rules) / sizeof(rules[0]);

    /* Create a new socket */
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    /* Set up the server address */
    memset(&serv_addr, 0, sizeof(serv_addr));
    portno = 5000;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    /* Bind the socket to the server address */
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    /* Listen for incoming connections */
    listen(sockfd, 5);

    /* Accept incoming connections */
    clilen = sizeof(cli_addr);
    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        /* Read the data from the client */
        memset(buffer, 0, sizeof(buffer));
        int n = read(newsockfd, buffer, sizeof(buffer));
        if (n < 0) {
            perror("ERROR reading from socket");
            exit(1);
        }

        /* Parse the data from the client */
        char *src_ip_str = strtok(buffer, " ");
        char *src_port_str = strtok(NULL, " ");
        char *dst_ip_str = strtok(NULL, " ");
        char *dst_port_str = strtok(NULL, " ");
        unsigned int src_ip = inet_addr(src_ip_str);
        unsigned short src_port = atoi(src_port_str);
        unsigned int dst_ip = inet_addr(dst_ip_str);
        unsigned short dst_port = atoi(dst_port_str);

        /* Check the rules */
        int action = 0;
        for (int i = 0; i < num_rules; i++) {
            if (rules[i].src_ip == src_ip && rules[i].src_port == src_port && rules[i].dst_ip == dst_ip && rules[i].dst_port == dst_port) {
                action = rules[i].action;
            }
        }

        /* Send the response to the client */
        memset(buffer, 0, sizeof(buffer));
        sprintf(buffer, "%d", action);
        n = write(newsockfd, buffer, strlen(buffer));
        if (n < 0) {
            perror("ERROR writing to socket");
            exit(1);
        }

        /* Close the connection */
        close(newsockfd);
    }

    /* Close the socket */
    close(sockfd);

    return 0;
}