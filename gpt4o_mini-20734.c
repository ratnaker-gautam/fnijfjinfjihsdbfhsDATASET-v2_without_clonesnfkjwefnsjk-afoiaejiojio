//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <netdb.h>

// Structure to hold the QoS statistics
typedef struct {
    char url[256];
    long response_time;
    long content_length;
} QoSData;

size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userdata) {
    // This function will be called by libcurl to write data
    return size * nmemb; // Just ignore the data
}

void monitor_qos(const char *url) {
    CURL *curl;
    CURLcode res;
    QoSData qos;

    strncpy(qos.url, url, sizeof(qos.url));
    qos.response_time = 0;
    qos.content_length = 0;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, qos.url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        
        // Follow redirects
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

        // Start time tracking
        struct timeval start, end;
        gettimeofday(&start, NULL);

        // Perform the request
        res = curl_easy_perform(curl);

        // End time tracking
        gettimeofday(&end, NULL);

        if(res == CURLE_OK) {
            double total_time;
            curl_easy_getinfo(curl, CURLINFO_TOTAL_TIME, &total_time);
            qos.response_time = (long)(total_time * 1000); // Convert to milliseconds
            
            // Get content length
            curl_easy_getinfo(curl, CURLINFO_CONTENT_LENGTH_DOWNLOAD, &qos.content_length);
        } else {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }
        
        curl_easy_cleanup(curl);

        printf("QoS Metrics for %s:\n", qos.url);
        printf("Response Time: %ld ms\n", qos.response_time);
        printf("Content Length: %ld bytes\n\n", (qos.content_length == -1) ? 0 : qos.content_length);
    }
}

void print_instructions() {
    printf("Welcome to the QoS Monitor!\n");
    printf("You can monitor the Quality of Service of any reachable URL.\n");
    printf("Type 'exit' to quit the program.\n");
    printf("Enter the URL (e.g., https://www.example.com): ");
}

int main() {
    char url[256];

    while (1) {
        print_instructions();
        fgets(url, sizeof(url), stdin);
        url[strcspn(url, "\n")] = 0; // Strip newline character
        if (strcmp(url, "exit") == 0) {
            printf("Exiting the QoS Monitor. Goodbye!\n");
            break;
        }
        monitor_qos(url);
    }

    return 0;
}