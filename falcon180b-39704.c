//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    size_t realsize = size * nmemb;
    char *data = (char*)malloc(realsize + 1);
    if(data) {
        memcpy(data, contents, realsize);
        data[realsize] = '\0';
        (*(FILE**)userp) = fopen("response.txt", "w");
        if(*(FILE**)userp) {
            fwrite(data, 1, realsize, *(FILE**)userp);
            fclose(*(FILE**)userp);
        }
        free(data);
    }
    return realsize;
}

int main(int argc, char **argv)
{
    CURL *curl;
    FILE *fp;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);

    curl = curl_easy_init();
    if(curl) {
        fp = fopen("request.txt", "r");
        if(fp) {
            curl_easy_setopt(curl, CURLOPT_URL, "http://example.com");
            curl_easy_setopt(curl, CURLOPT_POST, 1L);
            curl_easy_setopt(curl, CURLOPT_POSTFIELDS, fp);
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, &fp);

            res = curl_easy_perform(curl);
            if(res!= CURLE_OK) {
                fprintf(stderr, "curl_easy_perform() failed: %s\n",
                        curl_easy_strerror(res));
            }

            curl_easy_cleanup(curl);
        }
        fclose(fp);
    }

    curl_global_cleanup();

    return 0;
}