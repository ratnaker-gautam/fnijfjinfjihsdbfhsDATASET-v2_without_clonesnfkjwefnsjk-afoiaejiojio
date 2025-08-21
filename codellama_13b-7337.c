//Code Llama-13B DATASET v1.0 Category: Building a FTP Client ; Style: careful
/*
 * FTP Client Example Program
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define MAX_LINE 256
#define MAX_ARGS 10

void print_help(void)
{
    printf("Usage: ftp [-p port] [-h host] [filename]\n");
}

void send_file(int sockfd, char *filename)
{
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return;
    }

    char buf[1024];
    int n;
    while ((n = fread(buf, 1, sizeof(buf), fp)) > 0) {
        if (send(sockfd, buf, n, 0) < 0) {
            perror("Error sending file");
            return;
        }
    }

    fclose(fp);
}

void receive_file(int sockfd, char *filename)
{
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        perror("Error opening file");
        return;
    }

    char buf[1024];
    int n;
    while ((n = recv(sockfd, buf, sizeof(buf), 0)) > 0) {
        if (fwrite(buf, 1, n, fp) < 0) {
            perror("Error writing to file");
            return;
        }
    }

    fclose(fp);
}

int main(int argc, char **argv)
{
    int sockfd;
    struct sockaddr_in server;
    char *host = "127.0.0.1";
    int port = 21;
    char *filename = NULL;
    int opt;

    while ((opt = getopt(argc, argv, "p:h:")) != -1) {
        switch (opt) {
            case 'p':
                port = atoi(optarg);
                break;
            case 'h':
                host = optarg;
                break;
            default:
                print_help();
                return 1;
        }
    }

    if (optind < argc) {
        filename = argv[optind];
    } else {
        print_help();
        return 1;
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error opening socket");
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    if (inet_pton(AF_INET, host, &server.sin_addr) <= 0) {
        perror("Error resolving host");
        return 1;
    }

    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Error connecting");
        return 1;
    }

    if (filename[0] == '-') {
        receive_file(sockfd, &filename[1]);
    } else {
        send_file(sockfd, filename);
    }

    close(sockfd);
    return 0;
}