//Falcon2-11B DATASET v1.0 Category: Building a XML Parser ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    char* name;
    char* address;
    char* city;
    char* state;
    char* zip;
} Person;

int main() {
    char xml[] = "<person>\n"
                "   <name>John Doe</name>\n"
                "   <address>123 Main St</address>\n"
                "   <city>Anytown</city>\n"
                "   <state>CA</state>\n"
                "   <zip>12345</zip>\n"
                "</person>";

    int len = strlen(xml);
    char* cur_char = xml;
    char name[MAX_LEN];
    char address[MAX_LEN];
    char city[MAX_LEN];
    char state[MAX_LEN];
    char zip[MAX_LEN];
    int i = 0;
    while (cur_char[i]!= '\0') {
        if (cur_char[i] == '<') {
            if (i < len && xml[i+1] == '/') {
                printf("End of element\n");
                i++;
            } else {
                printf("Start of element\n");
                i++;
            }
        } else if (cur_char[i] == '>') {
            printf("End of element\n");
            i++;
        } else {
            printf("%c\n", cur_char[i]);
            i++;
        }
    }

    return 0;
}