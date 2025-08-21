//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

#define MAX_HOST_LEN 1024
#define DEFAULT_PORT 80
#define DEFAULT_INTERVAL 300
#define DEFAULT_COUNT 3

typedef struct {
    char *hostname;
    int port;
    int interval;
    int count;
} monitor_config_t;

void usage()
{
    printf("Usage: ./website_uptime_monitor [-h hostname] [-p port] [-i interval] [-c count]\n");
    printf("Where:\n");
    printf("  -h hostname: The hostname of the website to monitor. Defaults to \"google.com\".\n");
    printf("  -p port: The port number of the website to monitor. Defaults to 80.\n");
    printf("  -i interval: The interval (in seconds) between checks. Defaults to 300.\n");
    printf("  -c count: The number of checks to perform. Defaults to 3.\n");
}

int parse_args(int argc, char **argv, monitor_config_t *config)
{
    int c;
    while ((c = getopt(argc, argv, "h:p:i:c:")) != -1) {
        switch (c) {
            case 'h':
                config->hostname = optarg;
                break;
            case 'p':
                config->port = atoi(optarg);
                break;
            case 'i':
                config->interval = atoi(optarg);
                break;
            case 'c':
                config->count = atoi(optarg);
                break;
            default:
                return -1;
        }
    }
    return 0;
}

int create_socket()
{
    int sockfd;
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket() failed");
        return -1;
    }
    return sockfd;
}

int connect_to_server(int sockfd, const char *hostname, int port)
{
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(port);
    if (inet_pton(AF_INET, hostname, &servaddr.sin_addr) <= 0) {
        perror("inet_pton() failed");
        return -1;
    }
    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("connect() failed");
        return -1;
    }
    return 0;
}

int check_website(const char *hostname, int port)
{
    int sockfd;
    if ((sockfd = create_socket()) < 0) {
        return -1;
    }
    if (connect_to_server(sockfd, hostname, port) < 0) {
        close(sockfd);
        return -1;
    }
    close(sockfd);
    return 0;
}

int monitor_website(monitor_config_t *config)
{
    time_t start_time = time(NULL);
    int i;
    for (i = 0; i < config->count; i++) {
        printf("Checking website %s on port %d at %s\n", config->hostname, config->port, ctime(&start_time));
        if (check_website(config->hostname, config->port) < 0) {
            printf("Website is down\n");
            return -1;
        }
        printf("Website is up\n");
        sleep(config->interval);
    }
    return 0;
}

int main(int argc, char **argv)
{
    monitor_config_t config = {
        .hostname = "google.com",
        .port = DEFAULT_PORT,
        .interval = DEFAULT_INTERVAL,
        .count = DEFAULT_COUNT
    };
    if (parse_args(argc, argv, &config) < 0) {
        usage();
        return -1;
    }
    if (monitor_website(&config) < 0) {
        return -1;
    }
    return 0;
}