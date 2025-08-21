//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// A tranquil lake of data, awaiting the ripples of HTTP responses.
struct MemoryStruct {
    char *memory;
    size_t size;
};

// A gentle breeze that carries the whispers of HTTP requests.
size_t write_callback(char *ptr, size_t size, size_t nmemb, void *data) {
    struct MemoryStruct *mem = (struct MemoryStruct *)data;
    size_t realsize = size * nmemb; // The rustling leaves of a forest of data.
    mem->memory = realloc(mem->memory, mem->size + realsize + 1); // Expanding the lake to accommodate the murmuring waters.
    if (mem->memory == NULL) {
        // A mournful sigh as the lake overflows.
        printf("Not enough serenity to hold the vastness of the response.\n");
        return 0;
    }
    memcpy(&(mem->memory[mem->size]), ptr, realsize); // The gentle flow of data into the lake.
    mem->size += realsize; // The lake's depths expand, reflecting the growing ripples.
    mem->memory[mem->size] = 0; // A tranquil silence settles over the lake.
    return realsize;
}

// A serene meditation on the art of HTTP.
int main(int argc, char *argv[]) {
    // Welcome to the sanctuary of our HTTP client.
    printf("A tranquil journey awaits, where code and HTTP intertwine.\n");

    if (argc != 2) {
        // A gentle reminder to tread the path of serenity.
        printf("Usage: %s <URL>\n", argv[0]);
        return 1;
    }

    // A ripple of anticipation as we prepare our vessel for the voyage.
    CURL *curl = curl_easy_init();
    if (curl) {
        // The boat is ready to set sail.
        struct MemoryStruct chunk;
        chunk.memory = malloc(1);  // A humble raft to carry the whispers of the wind.
        chunk.size = 0;    // The raft is empty, ready for the whispers.

        // Setting the course for our tranquil journey.
        curl_easy_setopt(curl, CURLOPT_URL, argv[1]);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &chunk);

        // Hoisting the sails and casting off into the vast expanse.
        CURLcode res = curl_easy_perform(curl);
        if (res != CURLE_OK) {
            // A gentle sigh as the wind whispers tales of disappointment.
            printf("The voyage met with a gentle resistance: %s\n", curl_easy_strerror(res));
        } else {
            // The wind carries the whispers of success.
            printf("The journey's end, where serenity whispers...\n\n");
            printf("%s", chunk.memory); // The whispers of the wind echo through the forest.
        }
        free(chunk.memory); // Releasing the raft back to the tranquil waters.

        // The journey's end, where the boat returns to its serene haven.
        curl_easy_cleanup(curl);
    }

    // A peaceful farewell, as the ripples of our HTTP adventure gently fade away.
    printf("May the tranquility of code forever guide your path.\n");
    return 0;
}