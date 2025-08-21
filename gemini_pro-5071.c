//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>
#include <time.h>
#include <unistd.h>

// Define the maximum number of websites to monitor
#define MAX_WEBSITES 10

// Define the maximum length of a website URL
#define MAX_URL_LENGTH 256

// Define the maximum number of seconds between checks
#define MAX_CHECK_INTERVAL 3600

// Define the default check interval in seconds
#define DEFAULT_CHECK_INTERVAL 600

// Define the timeout for socket operations in seconds
#define TIMEOUT 5

// Define the user agent string
#define USER_AGENT "Website Uptime Monitor/1.0"

// Structure to store the details of a website
typedef struct website {
    char *url;
    time_t last_checked;
    int status_code;
} website_t;

// Function to get the status code of a website
int get_status_code(char *url) {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return -1;
    }

    // Set a timeout on the socket
    struct timeval timeout;
    timeout.tv_sec = TIMEOUT;
    timeout.tv_usec = 0;
    if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) == -1) {
        perror("setsockopt");
        close(sockfd);
        return -1;
    }

    // Get the IP address of the website
    struct hostent *hostent = gethostbyname(url);
    if (hostent == NULL) {
        perror("gethostbyname");
        close(sockfd);
        return -1;
    }

    // Connect to the website
    struct sockaddr_in sockaddr_in;
    sockaddr_in.sin_family = AF_INET;
    sockaddr_in.sin_port = htons(80);
    sockaddr_in.sin_addr = *(struct in_addr *)hostent->h_addr_list[0];
    if (connect(sockfd, (struct sockaddr *)&sockaddr_in, sizeof(sockaddr_in)) == -1) {
        perror("connect");
        close(sockfd);
        return -1;
    }

    // Send an HTTP request to the website
    char request[256];
    sprintf(request, "GET / HTTP/1.1\r\nHost: %s\r\nUser-Agent: %s\r\n\r\n", url, USER_AGENT);
    if (write(sockfd, request, strlen(request)) == -1) {
        perror("write");
        close(sockfd);
        return -1;
    }

    // Read the response from the website
    char response[256];
    int bytes_read = read(sockfd, response, sizeof(response));
    if (bytes_read == -1) {
        perror("read");
        close(sockfd);
        return -1;
    }

    // Close the socket
    close(sockfd);

    // Parse the response to get the status code
    char *status_code_str = strstr(response, "HTTP/1.1 ");
    if (status_code_str == NULL) {
        return -1;
    }

    status_code_str += 9;
    int status_code = atoi(status_code_str);

    return status_code;
}

// Function to check the status of a website
int check_website(website_t *website) {
    // Get the status code of the website
    int status_code = get_status_code(website->url);

    // Update the website's last checked time
    website->last_checked = time(NULL);

    // Update the website's status code
    website->status_code = status_code;

    return status_code;
}

// Function to print the status of a website
void print_website_status(website_t *website) {
    printf("Website: %s\n", website->url);
    printf("Last checked: %s", ctime(&website->last_checked));
    printf("Status code: %d\n", website->status_code);
    printf("\n");
}

// Function to monitor the status of a list of websites
void monitor_websites(website_t *websites, int num_websites, int check_interval) {
    while (1) {
        // Check the status of each website
        for (int i = 0; i < num_websites; i++) {
            check_website(&websites[i]);
        }

        // Print the status of each website
        for (int i = 0; i < num_websites; i++) {
            print_website_status(&websites[i]);
        }

        // Sleep for the specified check interval
        sleep(check_interval);
    }
}

// Main function
int main(int argc, char *argv[]) {
    // Check the command line arguments
    if (argc < 2) {
        printf("Usage: %s <url1> <url2> ... <urln>\n", argv[0]);
        return 1;
    }

    // Create an array of websites
    website_t websites[MAX_WEBSITES];

    // Initialize the websites
    for (int i = 0; i < MAX_WEBSITES; i++) {
        websites[i].url = NULL;
        websites[i].last_checked = 0;
        websites[i].status_code = 0;
    }

    // Parse the command line arguments
    int num_websites = 0;
    for (int i = 1; i < argc; i++) {
        if (num_websites >= MAX_WEBSITES) {
            printf("Error: Too many websites specified. Maximum is %d.\n", MAX_WEBSITES);
            return 1;
        }

        websites[num_websites].url = strdup(argv[i]);
        num_websites++;
    }

    // Get the check interval
    int check_interval = DEFAULT_CHECK_INTERVAL;
    if (argc >= 3) {
        check_interval = atoi(argv[2]);
        if (check_interval < 60 || check_interval > MAX_CHECK_INTERVAL) {
            printf("Error: Invalid check interval. Must be between 60 and %d seconds.\n", MAX_CHECK_INTERVAL);
            return 1;
        }
    }

    // Monitor the websites
    monitor_websites(websites, num_websites, check_interval);

    // Clean up
    for (int i = 0; i < num_websites; i++) {
        free(websites[i].url);
    }

    return 0;
}