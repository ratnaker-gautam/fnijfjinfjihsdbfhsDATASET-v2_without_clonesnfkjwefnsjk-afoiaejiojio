//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/time.h>
#include <time.h>

#define DEFAULT_PORT 80
#define DEFAULT_INTERVAL 60
#define MAX_URL_LENGTH 256

typedef struct {
    char *url;
    int port;
    int interval;
    int timeout;
    char *user_agent;
} website_monitor_config;

void print_usage(char *argv[]) {
    printf("Usage: %s <url> [options]\n", argv[0]);
    printf("Options:\n");
    printf("  -p <port>          Port to connect to (default: %d)\n", DEFAULT_PORT);
    printf("  -i <interval>      Interval between checks (seconds) (default: %d)\n", DEFAULT_INTERVAL);
    printf("  -t <timeout>       Timeout for HTTP requests (seconds) (default: 10)\n");
    printf("  -u <user-agent>    User-Agent string to use in HTTP requests (default: \"Website Uptime Monitor\")\n");
    exit(EXIT_FAILURE);
}

int parse_args(int argc, char *argv[], website_monitor_config *config) {
    int opt;
    while ((opt = getopt(argc, argv, "p:i:t:u:")) != -1) {
        switch (opt) {
            case 'p':
                config->port = atoi(optarg);
                break;
            case 'i':
                config->interval = atoi(optarg);
                break;
            case 't':
                config->timeout = atoi(optarg);
                break;
            case 'u':
                config->user_agent = optarg;
                break;
            default:
                print_usage(argv);
        }
    }
    if (optind >= argc) {
        print_usage(argv);
    }
    config->url = argv[optind];
    return 0;
}

int create_socket(struct sockaddr_in *addr, int port) {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    addr->sin_family = AF_INET;
    addr->sin_port = htons(port);

    return sockfd;
}

int connect_to_host(struct sockaddr_in *addr, website_monitor_config *config) {
    int sockfd = create_socket(addr, config->port);

    if (connect(sockfd, (struct sockaddr *)addr, sizeof(*addr)) == -1) {
        perror("connect");
        close(sockfd);
        return -1;
    }

    return sockfd;
}

int send_http_request(int sockfd, website_monitor_config *config) {
    char request[1024];
    snprintf(request, sizeof(request),
             "GET / HTTP/1.1\r\n"
             "Host: %s\r\n"
             "User-Agent: %s\r\n\r\n",
             config->url, config->user_agent);

    if (send(sockfd, request, strlen(request), 0) == -1) {
        perror("send");
        return -1;
    }

    return 0;
}

int receive_http_response(int sockfd) {
    char response[1024];
    int recv_len;

    recv_len = recv(sockfd, response, sizeof(response), 0);
    if (recv_len == -1) {
        perror("recv");
        return -1;
    }

    if (recv_len == 0) {
        fprintf(stderr, "Received empty response\n");
        return -1;
    }

    return 0;
}

int check_website(website_monitor_config *config) {
    struct sockaddr_in addr;
    struct hostent *host;
    int sockfd;

    host = gethostbyname(config->url);
    if (host == NULL) {
        fprintf(stderr, "gethostbyname: %s\n", hstrerror(h_errno));
        return -1;
    }

    memcpy(&addr.sin_addr.s_addr, host->h_addr_list[0], host->h_length);

    sockfd = connect_to_host(&addr, config);
    if (sockfd == -1) {
        return -1;
    }

    if (send_http_request(sockfd, config) == -1) {
        close(sockfd);
        return -1;
    }

    if (receive_http_response(sockfd) == -1) {
        close(sockfd);
        return -1;
    }

    close(sockfd);
    return 0;
}

int main(int argc, char *argv[]) {
    website_monitor_config config;

    config.url = NULL;
    config.port = DEFAULT_PORT;
    config.interval = DEFAULT_INTERVAL;
    config.timeout = 10;
    config.user_agent = "Website Uptime Monitor";

    if (parse_args(argc, argv, &config) == -1) {
        return EXIT_FAILURE;
    }

    while (1) {
        if (check_website(&config) == -1) {
            printf("%s is down!\n", config.url);
        } else {
            printf("%s is up!\n", config.url);
        }

        sleep(config.interval);
    }

    return EXIT_SUCCESS;
}