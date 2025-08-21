//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <getopt.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>

#define VERSION "1.0"

// Function prototypes
int check_uptime(char *host, int port, int timeout);
void print_help(void);
void print_version(void);

int main(int argc, char **argv)
{
    int opt;
    char *host = NULL;
    int port = 80;
    int timeout = 5;
    int verbose = 0;

    while ((opt = getopt(argc, argv, "h:p:t:v")) != -1)
    {
        switch (opt)
        {
        case 'h':
            host = optarg;
            break;
        case 'p':
            port = atoi(optarg);
            break;
        case 't':
            timeout = atoi(optarg);
            break;
        case 'v':
            verbose = 1;
            break;
        default:
            print_help();
            exit(EXIT_FAILURE);
        }
    }

    if (host == NULL)
    {
        fprintf(stderr, "Error: no host specified\n");
        exit(EXIT_FAILURE);
    }

    if (port <= 0 || port > 65535)
    {
        fprintf(stderr, "Error: invalid port number\n");
        exit(EXIT_FAILURE);
    }

    if (timeout <= 0)
    {
        fprintf(stderr, "Error: invalid timeout value\n");
        exit(EXIT_FAILURE);
    }

    if (verbose)
    {
        printf("Checking uptime for %s:%d with a timeout of %d seconds\n", host, port, timeout);
    }

    int result = check_uptime(host, port, timeout);

    if (result == 0)
    {
        if (verbose)
        {
            printf("Success: %s is up\n", host);
        }
        return EXIT_SUCCESS;
    }
    else
    {
        if (verbose)
        {
            printf("Error: %s is down\n", host);
        }
        return EXIT_FAILURE;
    }
}

int check_uptime(char *host, int port, int timeout)
{
    int sockfd, result;
    struct sockaddr_in serveraddr;
    struct hostent *hostent;

    // Get the host IP address
    hostent = gethostbyname(host);
    if (hostent == NULL)
    {
        return -1;
    }

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        return -1;
    }

    // Set the socket timeout
    struct timeval tv;
    tv.tv_sec = timeout;
    tv.tv_usec = 0;
    if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) == -1)
    {
        return -1;
    }

    // Connect to the server
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(port);
    serveraddr.sin_addr = *((struct in_addr *)hostent->h_addr);
    result = connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr));
    if (result == -1)
    {
        return -1;
    }

    // Close the socket
    close(sockfd);

    return 0;
}

void print_help(void)
{
    printf("Usage: uptime_monitor [options]\n");
    printf("Options:\n");
    printf("  -h  host  The hostname or IP address of the server to check\n");
    printf("  -p  port  The port number of the server to check (default: 80)\n");
    printf("  -t  timeout  The timeout in seconds (default: 5)\n");
    printf("  -v  verbose  Enable verbose output\n");
}

void print_version(void)
{
    printf("uptime_monitor version %s\n", VERSION);
}