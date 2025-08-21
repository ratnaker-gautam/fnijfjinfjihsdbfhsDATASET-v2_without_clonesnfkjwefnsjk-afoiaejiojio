//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <curl/curl.h>

#define MAX_STOCKS 100

typedef struct {
    char symbol[10];
    float price;
    float change;
} Stock;

typedef struct {
    Stock stocks[MAX_STOCKS];
    int count;
    pthread_mutex_t lock;
} StockMarket;

StockMarket market;

size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userdata) {
    strcat(userdata, ptr);
    return size * nmemb;
}

void* fetch_stock_data(void* arg) {
    Stock* stock = (Stock*)arg;
    CURL* curl;
    CURLcode res;

    char url[100];
    char response[512];
    memset(response, 0, sizeof(response));

    snprintf(url, sizeof(url), "https://api.example.com/stock/%s", stock->symbol);

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, response);
        res = curl_easy_perform(curl);
        if(res == CURLE_OK) {
            // Mock parsing the JSON response
            // Note: You would typically use a JSON parsing library to extract this data
            sscanf(response, "{\"price\": %f, \"change\": %f}", &stock->price, &stock->change);
        }
        curl_easy_cleanup(curl);
    }
    return NULL;
}

void* update_stock_prices(void* arg) {
    while (1) {
        pthread_mutex_lock(&market.lock);
        printf("\nUpdating stock prices...\n");
        
        for (int i = 0; i < market.count; i++) {
            printf("Fetching data for %s...\n", market.stocks[i].symbol);
            pthread_t thread;
            pthread_create(&thread, NULL, fetch_stock_data, &market.stocks[i]);
            pthread_detach(thread);
        }

        pthread_mutex_unlock(&market.lock);
        sleep(10);  // Update every 10 seconds
    }
    return NULL;
}

void display_stock_prices() {
    while (1) {
        pthread_mutex_lock(&market.lock);
        printf("\nCurrent Stock Prices:\n");
        
        for (int i = 0; i < market.count; i++) {
            printf("Symbol: %s, Price: %.2f, Change: %.2f\n",
                   market.stocks[i].symbol, 
                   market.stocks[i].price, 
                   market.stocks[i].change);
        }
        
        pthread_mutex_unlock(&market.lock);
        sleep(5);  // Display every 5 seconds
    }
}

void init_market() {
    market.count = 0;
    pthread_mutex_init(&market.lock, NULL);
}

void add_stock(const char* symbol) {
    pthread_mutex_lock(&market.lock);
    
    if (market.count < MAX_STOCKS) {
        strcpy(market.stocks[market.count].symbol, symbol);
        market.stocks[market.count].price = 0.0f;
        market.stocks[market.count].change = 0.0f;
        market.count++;
    } else {
        printf("Max stock limit reached.\n");
    }

    pthread_mutex_unlock(&market.lock);
}

int main() {
    init_market();

    add_stock("AAPL");
    add_stock("GOOGL");
    add_stock("TSLA");
    add_stock("AMZN");

    pthread_t price_updater_thread;
    pthread_create(&price_updater_thread, NULL, update_stock_prices, NULL);
    
    display_stock_prices();

    pthread_join(price_updater_thread, NULL); // Waiting for the updater thread to finish
    pthread_mutex_destroy(&market.lock);
    return 0;
}