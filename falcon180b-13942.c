//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <math.h>

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    size_t realsize = size * nmemb;
    char* data = (char*)userp;
    strncat(data, (char*)contents, realsize);
    return realsize;
}

int main()
{
    CURL* curl;
    CURLcode res;
    char readBuffer[100000];
    int maxSpeed = 0;
    double speed = 0;
    char* url = "https://speedtest.net/speedtest.php?test=1";
    char* agent = "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/58.0.3029.110 Safari/537.36";
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if(curl)
    {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);
        curl_easy_setopt(curl, CURLOPT_USERAGENT, agent);
        res = curl_easy_perform(curl);
        if(res == CURLE_OK)
        {
            char* speedText = strstr(readBuffer, "Your speed is");
            if(speedText)
            {
                char* token = strtok(speedText, " ");
                while(token!= NULL)
                {
                    if(strcmp(token, "Mbps") == 0)
                    {
                        speed = atof(strtok(NULL, " "));
                        if(speed > maxSpeed)
                            maxSpeed = speed;
                    }
                    token = strtok(NULL, " ");
                }
            }
        }
        curl_easy_cleanup(curl);
        curl_global_cleanup();
    }
    printf("Maximum speed: %.2f Mbps\n", maxSpeed);
    return 0;
}