//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <curl/curl.h>

#define MAX_STOCKS 100
#define STOCK_NAME_LENGTH 10
#define BUFFER_SIZE 1024

typedef struct {
    char name[STOCK_NAME_LENGTH];
    float price;
} Stock;

typedef struct {
    Stock stocks[MAX_STOCKS];
    int count;
    pthread_mutex_t lock;
} StockTracker;

StockTracker tracker;

// A method to update stock price from an online source (dummy implementation for local testing)
size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    strcat(userp, contents); // Append the content to the user buffer
    return size * nmemb;
}

// Function to get stock data from a mock API
void *getStockPrices(void *arg) {
    StockTracker *tracker = (StockTracker *) arg;

    CURL *curl;
    CURLcode res;
    char readBuffer[BUFFER_SIZE];
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    // Simulated stock retrieval URL
    const char *url = "http://fakeapi.com/stock"; // Example endpoint - use a real API in practice

    if (curl) {
        for (int i = 0; i < tracker->count; i++) {
            memset(readBuffer, 0, BUFFER_SIZE); // Clear the buffer
            curl_easy_setopt(curl, CURLOPT_URL, url);
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, readBuffer);
            res = curl_easy_perform(curl);

            if (res != CURLE_OK) {
                fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            }

            // In a real implementation, parse readBuffer for stock price
            float mock_price = (float)(rand() % 10000) / 100; // Random price for demo
            pthread_mutex_lock(&tracker->lock);
            tracker->stocks[i].price = mock_price;
            pthread_mutex_unlock(&tracker->lock);

            printf("Updated %s price to: %.2f\n", tracker->stocks[i].name, mock_price);
            sleep(1); // Simulate a delay for retrieval
        }
        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();
    return NULL;
}

// Function to display stock prices
void *displayStockPrices(void *arg) {
    StockTracker *tracker = (StockTracker *) arg;
    while (1) {
        pthread_mutex_lock(&tracker->lock);
        printf("\nCurrent Stock Prices:\n");
        for (int i = 0; i < tracker->count; i++) {
            printf("%s: %.2f\n", tracker->stocks[i].name, tracker->stocks[i].price);
        }
        pthread_mutex_unlock(&tracker->lock);
        sleep(5); // Update display every 5 seconds
    }
    return NULL;
}

// Initialization of stock tracker
void initializeStockTracker(StockTracker *tracker) {
    tracker->count = 0;
    pthread_mutex_init(&tracker->lock, NULL);
}

// Main function
int main() {
    pthread_t updateThread, displayThread;
    initializeStockTracker(&tracker);

    // Example stocks
    strcpy(tracker.stocks[tracker.count++].name, "AAPL");
    strcpy(tracker.stocks[tracker.count++].name, "GOOGL");
    strcpy(tracker.stocks[tracker.count++].name, "AMZN");
    strcpy(tracker.stocks[tracker.count++].name, "MSFT");

    pthread_create(&updateThread, NULL, getStockPrices, (void *)&tracker);
    pthread_create(&displayThread, NULL, displayStockPrices, (void *)&tracker);

    pthread_join(updateThread, NULL);
    pthread_join(displayThread, NULL);

    pthread_mutex_destroy(&tracker.lock);
    return 0;
}