//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <math.h>

static size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    return size * nmemb;
}

int main(int argc, char *argv[])
{
    CURL *curl;
    CURLcode res;
    long response_code;
    double download_speed, upload_speed;
    char server_name[50] = "speedtest.net";
    char url[100];
    FILE *fp;

    curl_global_init(CURL_GLOBAL_DEFAULT);

    curl = curl_easy_init();

    if(curl)
    {
        sprintf(url, "http://%s/speedtest", server_name);

        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, stdout);

        res = curl_easy_perform(curl);

        if(res!= CURLE_OK)
        {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        }
        else
        {
            response_code = 0;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);

            if(response_code == 200)
            {
                download_speed = 0;
                upload_speed = 0;

                // Extract download and upload speed from response
                char *ptr = strstr(stdout, "Download Speed:");
                if(ptr!= NULL)
                {
                    ptr += strlen("Download Speed:");
                    sscanf(ptr, "%lf", &download_speed);
                }

                ptr = strstr(stdout, "Upload Speed:");
                if(ptr!= NULL)
                {
                    ptr += strlen("Upload Speed:");
                    sscanf(ptr, "%lf", &upload_speed);
                }

                printf("Download Speed: %.2lf Mbps\n", download_speed);
                printf("Upload Speed: %.2lf Mbps\n", upload_speed);
            }
            else
            {
                printf("Server not available\n");
            }
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();

    return 0;
}