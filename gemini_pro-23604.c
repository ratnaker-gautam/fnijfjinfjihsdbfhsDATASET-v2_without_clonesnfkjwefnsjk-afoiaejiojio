//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

// Define the maximum number of websites to monitor
#define MAX_WEBSITES 10

// Define the timeout value for the connection
#define TIMEOUT_VALUE 10

// Define the default port number for the connection
#define DEFAULT_PORT 80

// Define the path to the file containing the list of websites to monitor
#define WEBSITES_FILE "websites.txt"

// Define the path to the file containing the results of the monitoring
#define RESULTS_FILE "results.txt"

// Define the status codes for the monitoring results
#define STATUS_UP 0
#define STATUS_DOWN 1
#define STATUS_ERROR 2

// Define the structure to store the information about a website
typedef struct website {
    char *url;
    int status;
    time_t last_checked;
} website;

// Define the function to get the IP address of a website
char *get_ip_address(char *url) {
    struct hostent *host;
    host = gethostbyname(url);
    if (host == NULL) {
        return NULL;
    }
    return inet_ntoa(*((struct in_addr *)host->h_addr));
}

// Define the function to check the uptime of a website
int check_uptime(char *url) {
    int sockfd, status;
    struct sockaddr_in servaddr;

    // Get the IP address of the website
    char *ip_address = get_ip_address(url);
    if (ip_address == NULL) {
        return STATUS_ERROR;
    }

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        return STATUS_ERROR;
    }

    // Set the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(DEFAULT_PORT);
    servaddr.sin_addr.s_addr = inet_addr(ip_address);

    // Set the timeout value for the connection
    struct timeval tv;
    tv.tv_sec = TIMEOUT_VALUE;
    tv.tv_usec = 0;
    if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) < 0) {
        close(sockfd);
        return STATUS_ERROR;
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        close(sockfd);
        return STATUS_DOWN;
    }

    // Close the socket
    close(sockfd);

    // Return the status of the website
    return STATUS_UP;
}

// Define the function to read the list of websites from a file
website *read_websites_from_file() {
    FILE *fp;
    char line[1024];
    int num_websites = 0;
    website *websites;

    // Open the file containing the list of websites
    fp = fopen(WEBSITES_FILE, "r");
    if (fp == NULL) {
        return NULL;
    }

    // Count the number of websites in the file
    while (fgets(line, sizeof(line), fp) != NULL) {
        num_websites++;
    }

    // Allocate memory for the array of websites
    websites = malloc(sizeof(website) * num_websites);
    if (websites == NULL) {
        fclose(fp);
        return NULL;
    }

    // Read the list of websites from the file
    rewind(fp);
    int i = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Remove the newline character from the line
        line[strlen(line) - 1] = '\0';

        // Allocate memory for the URL
        websites[i].url = malloc(strlen(line) + 1);
        if (websites[i].url == NULL) {
            fclose(fp);
            free(websites);
            return NULL;
        }

        // Copy the URL to the array of websites
        strcpy(websites[i].url, line);

        // Set the status of the website to unknown
        websites[i].status = STATUS_ERROR;

        // Set the last checked time of the website to the current time
        websites[i].last_checked = time(NULL);

        i++;
    }

    // Close the file
    fclose(fp);

    // Return the array of websites
    return websites;
}

// Define the function to write the results of the monitoring to a file
void write_results_to_file(website *websites, int num_websites) {
    FILE *fp;
    int i;

    // Open the file containing the results of the monitoring
    fp = fopen(RESULTS_FILE, "w");
    if (fp == NULL) {
        return;
    }

    // Write the results of the monitoring to the file
    for (i = 0; i < num_websites; i++) {
        fprintf(fp, "%s: %s\n", websites[i].url, websites[i].status == STATUS_UP ? "UP" : "DOWN");
    }

    // Close the file
    fclose(fp);
}

// Define the main function
int main() {
    // Read the list of websites from the file
    website *websites = read_websites_from_file();
    if (websites == NULL) {
        return -1;
    }

    // Check the uptime of the websites
    int i;
    for (i = 0; i < MAX_WEBSITES; i++) {
        websites[i].status = check_uptime(websites[i].url);
    }

    // Write the results of the monitoring to the file
    write_results_to_file(websites, MAX_WEBSITES);

    // Free the memory allocated for the websites
    for (i = 0; i < MAX_WEBSITES; i++) {
        free(websites[i].url);
    }
    free(websites);

    return 0;
}