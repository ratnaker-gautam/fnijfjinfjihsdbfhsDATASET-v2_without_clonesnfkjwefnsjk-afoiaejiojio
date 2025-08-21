//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <curl/curl.h>

#define MAX_COMPANIES 10
#define MAX_STOCK_NAME_LEN 20

typedef struct {
    char stock_name[MAX_STOCK_NAME_LEN];
    double stock_price;
    time_t last_updated;
} stock_t;

stock_t stocks[MAX_COMPANIES];

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    size_t realsize = size * nmemb;
    char* data = (char*)contents;
    FILE* fp = (FILE*)userp;

    fwrite(data, realsize, 1, fp);

    return realsize;
}

int main()
{
    CURL* curl;
    FILE* fp;
    char url[100];
    char line[100];
    int i;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        for(i = 0; i < MAX_COMPANIES; i++) {
            sprintf(url, "https://api.iextrading.com/1.0/stock/%s/quote", "AAPL");
            fp = fopen("stocks.txt", "w");

            curl_easy_setopt(curl, CURLOPT_URL, url);
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);

            curl_easy_perform(curl);
            curl_easy_cleanup(curl);

            fclose(fp);
        }
    }

    curl_global_cleanup();

    return 0;
}