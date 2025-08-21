//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: mind-bending
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<curl/curl.h>
#include<pthread.h>

//Function to check if website is up
size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    ((char*)userp)[nmemb*size - 1] = 0;
    char *response = (char*)userp;
    if(strstr(response, "200")!= NULL)
        printf("Website is up!\n");
    else
        printf("Website is down!\n");
    free(response);
    return size * nmemb;
}

//Thread to monitor website
void *monitor(void *arg)
{
    while(1)
    {
        CURL *curl;
        CURLcode res;
        curl_global_init(CURL_GLOBAL_DEFAULT);
        curl = curl_easy_init();
        if(curl)
        {
            char url[100] = "http://example.com";
            res = curl_easy_setopt(curl, CURLOPT_URL, url);
            res = curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
            res = curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void*)malloc(100));
            res = curl_easy_perform(curl);
            if(res!= CURLE_OK)
                fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            curl_easy_cleanup(curl);
        }
        sleep(60);
    }
    return NULL;
}

int main()
{
    pthread_t thread_id;
    int ret;
    ret = pthread_create(&thread_id, NULL, monitor, NULL);
    if(ret!= 0)
    {
        printf("Error: Unable to create thread\n");
        exit(1);
    }
    printf("Thread created successfully\n");
    pthread_join(thread_id, NULL);
    return 0;
}