//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <curl/curl.h>

// Function to check if the website is up or down
size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    char *buffer = (char*)malloc(size*nmemb);
    memcpy(buffer, contents, size*nmemb);
    printf("%s", buffer);
    free(buffer);
    return size * nmemb;
}

// Recursive function to monitor the website uptime
void monitor_website(char *url)
{
    CURL *curl;
    CURLcode res;
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    
    if(curl)
    {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        res = curl_easy_perform(curl);
        if(res!= CURLE_OK)
        {
            printf("Error: %s\n", curl_easy_strerror(res));
        }
        curl_easy_cleanup(curl);
    }
    else
    {
        printf("Error: Failed to initialize curl\n");
    }
}

// Main function to start the monitoring process
int main()
{
    char *url = "https://www.google.com";
    int interval = 60; // Monitor the website every 60 seconds
    
    while(1)
    {
        monitor_website(url);
        printf("\nWebsite is up and running\n");
        sleep(interval);
    }
    
    return 0;
}