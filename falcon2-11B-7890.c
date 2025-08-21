//Falcon2-11B DATASET v1.0 Category: Building a JSON Parser ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert a string to an integer
int stringToInteger(char *str) {
    int value = 0;
    int sign = 1;
    int i = 0;
    while (str[i]!= '\0') {
        if (str[i] >= '0' && str[i] <= '9') {
            value = value * 10 + (str[i] - '0');
        } else if (str[i] == '-') {
            sign = -1;
        } else if (str[i] == '+') {
            sign = 1;
        }
        i++;
    }
    return sign * value;
}

// Function to print a JSON object
void printJSONObject(char *obj, int size) {
    char *str = malloc(size + 1);
    strcpy(str, obj);

    int i = 0;
    while (str[i]!= '\0') {
        if (str[i] == '{') {
            printf("{\n");
            i++;
        } else if (str[i] == '}') {
            printf("}\n");
            i++;
        } else if (str[i] == ',') {
            printf(",");
            i++;
        } else if (str[i] == ':') {
            printf(":");
            i++;
        } else {
            printf("%c", str[i]);
            i++;
        }
    }

    free(str);
}

// Main function
int main() {
    char *jsonStr = "{\"name\":\"John\",\"age\":30,\"city\":\"New York\"}";
    int jsonSize = strlen(jsonStr);

    char *name = malloc(jsonSize + 1);
    char *age = malloc(jsonSize + 1);
    char *city = malloc(jsonSize + 1);

    strncpy(name, jsonStr + 5, jsonSize - 5);
    strncpy(age, jsonStr + 9, jsonSize - 9);
    strncpy(city, jsonStr + 13, jsonSize - 13);

    int nameInt = stringToInteger(name);
    int ageInt = stringToInteger(age);
    int cityInt = stringToInteger(city);

    printf("Name: %s (%d)\n", name, nameInt);
    printf("Age: %s (%d)\n", age, ageInt);
    printf("City: %s (%d)\n", city, cityInt);

    printJSONObject(jsonStr, jsonSize);

    return 0;
}