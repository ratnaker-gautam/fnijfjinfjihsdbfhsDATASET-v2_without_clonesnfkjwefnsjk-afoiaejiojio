//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <curl/curl.h>

#define MAX_STOCKS 10
#define BUFFER_SIZE 256

typedef struct {
    char symbol[10];
    float price;
} Stock;

typedef struct {
    Stock stocks[MAX_STOCKS];
    int count;
    pthread_mutex_t lock;
} StockMarket;

StockMarket market;

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    // This function is called by libcurl as soon as there is data received
    strcat(userp, contents);
    return size * nmemb;
}

void* fetch_stock_data(void* arg) {
    char buffer[BUFFER_SIZE];
    Stock* stock = (Stock*)arg;
    sprintf(buffer, "https://api.example.com/stock/%s", stock->symbol); // Replace with actual API

    CURL* curl = curl_easy_init();
    if(curl) {
        char response[BUFFER_SIZE];
        response[0] = '\0';
        
        curl_easy_setopt(curl, CURLOPT_URL, buffer);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, response);
        
        CURLcode res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        } else {
            // Parse response to extract price (this simple example assumes the response is a simple float)
            pthread_mutex_lock(&market.lock);
            stock->price = atof(response); // Convert string to float
            pthread_mutex_unlock(&market.lock);
        }
        curl_easy_cleanup(curl);
    }
    return NULL;
}

void display_stock_data() {
    while(1) {
        pthread_mutex_lock(&market.lock);
        printf("\nCurrent Stock Prices:\n");
        for(int i = 0; i < market.count; i++) {
            printf("%s: $%.2f\n", market.stocks[i].symbol, market.stocks[i].price);
        }
        pthread_mutex_unlock(&market.lock);
        sleep(5);
    }
}

int main() {
    // Initialize stock market
    market.count = 0;
    pthread_mutex_init(&market.lock, NULL);

    // Sample stock symbols
    strcpy(market.stocks[0].symbol, "AAPL");
    strcpy(market.stocks[1].symbol, "GOOGL");
    strcpy(market.stocks[2].symbol, "AMZN");
    strcpy(market.stocks[3].symbol, "MSFT");
    market.count = 4;

    // Create threads to fetch stock data
    pthread_t threads[MAX_STOCKS];
    for(int i = 0; i < market.count; i++) {
        pthread_create(&threads[i], NULL, fetch_stock_data, (void*)&market.stocks[i]);
    }

    // Start displaying stock data
    display_stock_data();

    // Cleanup
    for(int i = 0; i < market.count; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&market.lock);
    return 0;
}