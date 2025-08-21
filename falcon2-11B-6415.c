//Falcon2-11B DATASET v1.0 Category: Building a XML Parser ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
int xml_data_length = 0;
char* xml_data = NULL;
char* xml_buffer = NULL;

void* xml_parser(void* arg) {
    while(1) {
        pthread_mutex_lock(&lock);
        if(xml_data_length == 0) {
            pthread_mutex_unlock(&lock);
            return NULL;
        }
        pthread_mutex_unlock(&lock);
        
        char* data_ptr = xml_buffer;
        int data_length = xml_data_length;
        
        xml_data_length = 0;
        xml_data = NULL;
        
        xml_buffer = NULL;
        
        printf("XML data received: %s\n", data_ptr);
        // Process the data here
        pthread_mutex_lock(&lock);
        xml_data_length = data_length;
        xml_data = malloc(data_length * sizeof(char));
        strcpy(xml_data, data_ptr);
        pthread_mutex_unlock(&lock);
    }
}

int main() {
    char* xml_data = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n<root>\n  <element1>Hello World</element1>\n  <element2>123</element2>\n</root>";
    xml_data_length = strlen(xml_data);
    xml_buffer = malloc(xml_data_length + 1);
    strcpy(xml_buffer, xml_data);
    
    pthread_t thread;
    pthread_create(&thread, NULL, xml_parser, NULL);
    pthread_join(thread, NULL);
    
    free(xml_buffer);
    free(xml_data);
    
    return 0;
}