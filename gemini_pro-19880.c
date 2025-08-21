//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>

#define MAX_URLS 100
#define MAX_CHECK_INTERVAL 3600
#define MAX_DOWNTIME_THRESHOLD 300
#define DEFAULT_CHECK_INTERVAL 300
#define DEFAULT_DOWNTIME_THRESHOLD 60

typedef struct url_info {
    char *url;
    time_t last_checked;
    int status_code;
    int downtime;
    int is_down;
} url_info;

url_info urls[MAX_URLS];
int num_urls;
int check_interval;
int downtime_threshold;

void sigint_handler(int sig) {
    printf("Caught SIGINT, exiting...\n");
    exit(0);
}

void check_urls() {
    int i, sockfd;
    struct sockaddr_in addr;
    char buf[1024];
    time_t now;

    for (i = 0; i < num_urls; i++) {
        now = time(NULL);
        if (now - urls[i].last_checked < check_interval) {
            continue;
        }

        sockfd = socket(AF_INET, SOCK_STREAM, 0);
        if (sockfd == -1) {
            perror("socket");
            exit(1);
        }

        memset(&addr, 0, sizeof(addr));
        addr.sin_family = AF_INET;
        addr.sin_port = htons(80);
        if (inet_pton(AF_INET, urls[i].url, &addr.sin_addr) != 1) {
            perror("inet_pton");
            exit(1);
        }

        if (connect(sockfd, (struct sockaddr *)&addr, sizeof(addr)) != 0) {
            perror("connect");
            urls[i].status_code = -1;
            urls[i].is_down = 1;
            urls[i].downtime += now - urls[i].last_checked;
        } else {
            send(sockfd, "GET / HTTP/1.0\r\n\r\n", 18, 0);
            recv(sockfd, buf, sizeof(buf), 0);
            urls[i].status_code = 200;
            urls[i].is_down = 0;
        }

        close(sockfd);
        urls[i].last_checked = now;
    }
}

void print_report() {
    int i;

    printf("Website Uptime Monitor Report\n");
    printf("================================\n");
    printf("Number of URLs: %d\n", num_urls);
    printf("Check interval: %d seconds\n", check_interval);
    printf("Downtime threshold: %d seconds\n", downtime_threshold);
    printf("\n");
    printf("URL                 Status Code   Downtime (seconds)\n");
    printf("-----------------------------------------------------\n");
    for (i = 0; i < num_urls; i++) {
        printf("%-20s", urls[i].url);
        if (urls[i].status_code == -1) {
            printf("    N/A");
        } else {
            printf("        %d", urls[i].status_code);
        }
        if (urls[i].is_down) {
            printf("            %d", urls[i].downtime);
        } else {
            printf("             0");
        }
        printf("\n");
    }
}

int main(int argc, char **argv) {
    int i, opt;
    char *config_file;

    signal(SIGINT, sigint_handler);

    config_file = "config.txt";
    check_interval = DEFAULT_CHECK_INTERVAL;
    downtime_threshold = DEFAULT_DOWNTIME_THRESHOLD;

    while ((opt = getopt(argc, argv, "c:t:d:h")) != -1) {
        switch (opt) {
            case 'c':
                config_file = optarg;
                break;
            case 't':
                check_interval = atoi(optarg);
                if (check_interval < 60 || check_interval > MAX_CHECK_INTERVAL) {
                    fprintf(stderr, "Invalid check interval: %s\n", optarg);
                    exit(1);
                }
                break;
            case 'd':
                downtime_threshold = atoi(optarg);
                if (downtime_threshold < 60 || downtime_threshold > MAX_DOWNTIME_THRESHOLD) {
                    fprintf(stderr, "Invalid downtime threshold: %s\n", optarg);
                    exit(1);
                }
                break;
            case 'h':
                printf("Usage: %s [options]\n", argv[0]);
                printf("Options:\n");
                printf("  -c config_file      Path to configuration file (default: config.txt)\n");
                printf("  -t check_interval   Check interval in seconds (default: 300)\n");
                printf("  -d downtime_threshold   Downtime threshold in seconds (default: 60)\n");
                printf("  -h                  Display this help message\n");
                exit(0);
        }
    }

    FILE *fp;
    fp = fopen(config_file, "r");
    if (fp == NULL) {
        perror("fopen");
        exit(1);
    }

    while (fgets(urls[num_urls].url, 1024, fp) != NULL) {
        urls[num_urls].url[strlen(urls[num_urls].url) - 1] = '\0';
        urls[num_urls].last_checked = time(NULL);
        urls[num_urls].status_code = -1;
        urls[num_urls].downtime = 0;
        urls[num_urls].is_down = 0;
        num_urls++;
    }

    fclose(fp);

    while (1) {
        check_urls();
        print_report();
        sleep(check_interval);
    }

    return 0;
}