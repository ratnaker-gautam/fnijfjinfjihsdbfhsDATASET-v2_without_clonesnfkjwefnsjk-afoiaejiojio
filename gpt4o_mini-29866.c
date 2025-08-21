//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <curl/curl.h>

#define MAX_STOCKS 5
#define URL_TEMPLATE "https://api.example.com/stocks/%s"

typedef struct {
    char symbol[6];
    float price;
} Stock;

typedef struct {
    Stock stocks[MAX_STOCKS];
    int stock_count;
    pthread_mutex_t mutex;
} StockMarket;

StockMarket stock_market;

size_t write_callback(void *contents, size_t length, size_t nmemb, void *userp) {
    sscanf(contents, "{ \"price\": %f }", (float *)userp);
    return length * nmemb;
}

void *fetch_stock_data(void *arg) {
    Stock *stock = (Stock *)arg;
    CURL *curl;
    float price = 0.0;
    char url[100];

    snprintf(url, sizeof(url), URL_TEMPLATE, stock->symbol);

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &price);
        curl_easy_perform(curl);
        curl_easy_cleanup(curl);

        pthread_mutex_lock(&stock_market.mutex);
        stock->price = price;
        pthread_mutex_unlock(&stock_market.mutex);
    } else {
        fprintf(stderr, "Failed to initialize CURL for %s\n", stock->symbol);
    }

    return NULL;
}

void print_stock_prices() {
    pthread_mutex_lock(&stock_market.mutex);
    printf("Current Stock Prices:\n");
    for (int i = 0; i < stock_market.stock_count; i++) {
        if (stock_market.stocks[i].price > 0) {
            printf("%s: $%.2f\n", stock_market.stocks[i].symbol, stock_market.stocks[i].price);
        }
    }
    pthread_mutex_unlock(&stock_market.mutex);
}

void *update_stock_prices(void *arg) {
    while (1) {
        pthread_t threads[MAX_STOCKS];
        for (int i = 0; i < stock_market.stock_count; i++) {
            pthread_create(&threads[i], NULL, fetch_stock_data, (void *)&stock_market.stocks[i]);
        }
        for (int i = 0; i < stock_market.stock_count; i++) {
            pthread_join(threads[i], NULL);
        }
        print_stock_prices();
        sleep(5);
    }
    return NULL;
}

int main() {
    pthread_mutex_init(&stock_market.mutex, NULL);
    
    // Sample stocks to track
    snprintf(stock_market.stocks[0].symbol, sizeof(stock_market.stocks[0].symbol), "AAPL");
    snprintf(stock_market.stocks[1].symbol, sizeof(stock_market.stocks[1].symbol), "GOOGL");
    snprintf(stock_market.stocks[2].symbol, sizeof(stock_market.stocks[2].symbol), "AMZN");
    snprintf(stock_market.stocks[3].symbol, sizeof(stock_market.stocks[3].symbol), "MSFT");
    snprintf(stock_market.stocks[4].symbol, sizeof(stock_market.stocks[4].symbol), "TSLA");
    stock_market.stock_count = 5; // Number of stocks to track

    pthread_t updater_thread;
    pthread_create(&updater_thread, NULL, update_stock_prices, NULL);
    pthread_join(updater_thread, NULL);

    pthread_mutex_destroy(&stock_market.mutex);
    return 0;
}