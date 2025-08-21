//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <curl/curl.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define SERVER_NAME "www.example.com"
#define PORT 80

static size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    return size * nmemb;
}

int main(int argc, char *argv[])
{
    CURL* curl;
    CURLcode res;
    FILE* logfile;
    struct sockaddr_in server_addr;
    int sockfd;
    int opt;
    int addrlen;
    int bytes_read;
    char buffer[1024];
    char log_entry[100];
    time_t current_time;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl)
    {
        curl_easy_setopt(curl, CURLOPT_URL, SERVER_NAME);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, NULL);

        res = curl_easy_perform(curl);

        if(res!= CURLE_OK)
        {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        }
        else
        {
            fprintf(stdout, "Server is up and running!\n");
        }

        curl_easy_cleanup(curl);
    }
    else
    {
        fprintf(stderr, "curl_easy_init() failed\n");
    }

    logfile = fopen("server_status.log", "a+");

    if(logfile)
    {
        time(&current_time);
        strftime(log_entry, sizeof(log_entry), "%Y-%m-%d %H:%M:%S", localtime(&current_time));
        fprintf(logfile, "%s: Server is up and running!\n", log_entry);
        fclose(logfile);
    }
    else
    {
        perror("fopen");
    }

    return 0;
}