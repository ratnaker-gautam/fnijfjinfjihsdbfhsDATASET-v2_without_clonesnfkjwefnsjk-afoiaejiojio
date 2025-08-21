//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Structure to store stock information
typedef struct Stock {
    char *symbol;
    double price;
    double change;
    double percent_change;
} Stock;

// Function to get stock information from Yahoo Finance
int get_stock_info(Stock *stock) {
    CURL *curl;
    CURLcode res;
    char url[256];
    char buffer[1024];

    // Initialize CURL
    curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "curl_easy_init() failed\n");
        return -1;
    }

    // Set URL
    sprintf(url, "https://query1.finance.yahoo.com/v7/finance/quote?symbols=%s", stock->symbol);

    // Set options
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, &buffer);

    // Perform request
    res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        return -1;
    }

    // Parse response
    char *start, *end;
    start = strstr(buffer, "\"regularMarketPrice\":");
    if (!start) {
        fprintf(stderr, "Could not find regular market price\n");
        curl_easy_cleanup(curl);
        return -1;
    }
    end = strchr(start, ',');
    if (!end) {
        fprintf(stderr, "Could not find end of regular market price\n");
        curl_easy_cleanup(curl);
        return -1;
    }
    *end = '\0';
    stock->price = atof(start + 22);

    start = strstr(buffer, "\"regularMarketChange\":");
    if (!start) {
        fprintf(stderr, "Could not find regular market change\n");
        curl_easy_cleanup(curl);
        return -1;
    }
    end = strchr(start, ',');
    if (!end) {
        fprintf(stderr, "Could not find end of regular market change\n");
        curl_easy_cleanup(curl);
        return -1;
    }
    *end = '\0';
    stock->change = atof(start + 23);

    start = strstr(buffer, "\"regularMarketChangePercent\":");
    if (!start) {
        fprintf(stderr, "Could not find regular market change percent\n");
        curl_easy_cleanup(curl);
        return -1;
    }
    end = strchr(start, ',');
    if (!end) {
        fprintf(stderr, "Could not find end of regular market change percent\n");
        curl_easy_cleanup(curl);
        return -1;
    }
    *end = '\0';
    stock->percent_change = atof(start + 29) * 100;

    // Cleanup
    curl_easy_cleanup(curl);

    return 0;
}

// Function to print stock information
void print_stock_info(Stock *stock) {
    printf("%s\t%.2f\t%.2f\t%.2f%%\n", stock->symbol, stock->price, stock->change, stock->percent_change);
}

// Main function
int main(int argc, char *argv[]) {
    // Check arguments
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <stock symbol>\n", argv[0]);
        return -1;
    }

    // Create stock
    Stock stock;
    stock.symbol = argv[1];
    stock.price = 0.0;
    stock.change = 0.0;
    stock.percent_change = 0.0;

    // Get stock information
    if (get_stock_info(&stock) != 0) {
        fprintf(stderr, "Could not get stock information\n");
        return -1;
    }

    // Print stock information
    print_stock_info(&stock);

    return 0;
}