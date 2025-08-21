//Falcon2-11B DATASET v1.0 Category: Building a JSON Parser ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to parse a JSON string and calculate the sum of all values
int calculateSum(const char *json) {
    int sum = 0;
    const char *ptr = json;
    
    // Skip over the opening and closing brackets
    while (*ptr!= 0 && *ptr!= '{' && *ptr!= '}') {
        ptr++;
    }
    
    // Parse the JSON object
    while (*ptr!= '}') {
        if (*ptr == ':') {
            ptr++;
            const char *key = ptr;
            while (*ptr!= 0 && *ptr!= '\"') {
                key++;
                ptr++;
            }
            char *keyValue = malloc(key - ptr + 1);
            memcpy(keyValue, ptr, key - ptr);
            keyValue[key - ptr] = 0;
            
            ptr = key;
        } else if (*ptr == '\"') {
            ptr++;
        } else {
            ptr++;
        }
        
        // Parse the value
        while (*ptr!= 0 && *ptr!= ',' && *ptr!= '}') {
            sum += atoi(ptr);
            ptr++;
        }
        
        // Check for commas
        if (*ptr == ',' || *ptr == '}') {
            ptr++;
        }
    }
    
    return sum;
}

int main() {
    // Test the JSON parser with a sample JSON string
    const char *json = "{\"name\":\"John\",\"age\":30,\"city\":\"New York\"}";
    int sum = calculateSum(json);
    printf("The sum of all values in the JSON object is: %d\n", sum);
    
    return 0;
}