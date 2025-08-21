//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: intelligent
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_STOCKS 10

struct stock_data {
    char *name;
    double price;
    double change;
};

static struct stock_data stocks[MAX_STOCKS];
static int num_stocks = 0;

static size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp) {
    char *ptr = (char *)userp;
    memcpy(ptr, contents, size * nmemb);
    *ptr += size * nmemb;
    return size * nmemb;
}

int main(int argc, char **argv) {
    CURL *curl;
    CURLcode res;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <stock symbol>\n", argv[0]);
        return 1;
    }

    // Initialize cURL
    curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "curl_easy_init() failed\n");
        return 1;
    }

    // Set the URL to query
    char url[128];
    sprintf(url, "https://finance.yahoo.com/quote/%s/?p=%s", argv[1], argv[1]);
    curl_easy_setopt(curl, CURLOPT_URL, url);

    // Set the callback function for the response
    char response[1024] = {0};
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, response);

    // Perform the request
    res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        return 1;
    }

    // Parse the response
    char *ptr = response;
    char *name = strtok(ptr, "\n");
    char *price = strtok(NULL, "\n");
    char *change = strtok(NULL, "\n");

    // Store the data in the stock_data struct
    stocks[num_stocks].name = name;
    stocks[num_stocks].price = atof(price);
    stocks[num_stocks].change = atof(change);

    // Increment the number of stocks
    num_stocks++;

    // Clean up cURL
    curl_easy_cleanup(curl);

    // Print the stock data
    for (int i = 0; i < num_stocks; i++) {
        printf("%s: $%.2f (%+.2f%%)\n", stocks[i].name, stocks[i].price, stocks[i].change);
    }

    return 0;
}