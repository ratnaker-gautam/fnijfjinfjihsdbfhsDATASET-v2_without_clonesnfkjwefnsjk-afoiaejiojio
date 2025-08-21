//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <curl/curl.h>

#define MAX_COMPANIES 100
#define MAX_SYMBOLS 10
#define MAX_DATA_POINTS 1000

typedef struct {
    char symbol[MAX_SYMBOLS];
    double price;
    time_t timestamp;
} data_point_t;

typedef struct {
    char name[MAX_COMPANIES];
    char symbol[MAX_SYMBOLS];
} company_t;

company_t companies[MAX_COMPANIES] = {{"Apple", "AAPL"}, {"Google", "GOOG"}, {"Microsoft", "MSFT"}};
data_point_t data_points[MAX_COMPANIES][MAX_DATA_POINTS];
int num_data_points[MAX_COMPANIES] = {0};

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    size_t realsize = size * nmemb;
    strcat((char*)userp, (char*)contents);
    return realsize;
}

int main() {
    CURL* curl;
    FILE* fp;
    char url[100];
    char response[100000];
    company_t* company;
    data_point_t* data_point;
    int i, j;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(!curl) {
        fprintf(stderr, "curl_easy_init() failed\n");
        return 1;
    }

    for(i = 0; i < MAX_COMPANIES; i++) {
        company = &companies[i];
        sprintf(url, "https://www.google.com/finance/quote/%s:NASDAQ", company->symbol);
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, response);
        curl_easy_perform(curl);

        data_point = &data_points[i][0];
        data_point->symbol[0] = '\0';
        for(j = 0; j < strlen(response); j++) {
            if(isdigit(response[j]) || response[j] == '.') {
                strncat(data_point->symbol, &response[j], 1);
            }
        }
        data_point->price = atof(data_point->symbol);
        data_point->timestamp = time(NULL);
        num_data_points[i]++;
    }

    for(i = 0; i < MAX_COMPANIES; i++) {
        fp = fopen(companies[i].name, "w");
        for(j = 0; j < num_data_points[i]; j++) {
            data_point = &data_points[i][j];
            fprintf(fp, "%s,%.2f,%ld\n", data_point->symbol, data_point->price, data_point->timestamp);
        }
        fclose(fp);
    }

    curl_easy_cleanup(curl);
    curl_global_cleanup();

    return 0;
}