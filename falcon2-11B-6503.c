//Falcon2-11B DATASET v1.0 Category: Building a JSON Parser ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define JSON_KEY "key"
#define JSON_VALUE "value"
#define JSON_END '}'

/* function to parse JSON string */
void parseJSON(char *str)
{
    char *ptr;

    /* initialize pointers */
    ptr = str;
    char *key = (char *)malloc(sizeof(char) * 100);
    char *value = (char *)malloc(sizeof(char) * 100);

    while (*ptr!= '\0')
    {
        if (*ptr == '{' || *ptr == '}')
        {
            if (ptr!= str)
            {
                ptr++;
            }
        }
        else if (*ptr == '\"')
        {
            ptr++;
            while (*ptr!= '\"')
            {
                key[strlen(key)] = *ptr;
                ptr++;
            }
            key[strlen(key)] = '\0';
            printf("%s\n", key);
            key = (char *)malloc(sizeof(char) * 100);
        }
        else if (*ptr == ':')
        {
            ptr++;
            while (*ptr!= ',' && *ptr!= '}')
            {
                value[strlen(value)] = *ptr;
                ptr++;
            }
            value[strlen(value)] = '\0';
            printf("\"%s\":\"%s\"\n", key, value);
            key = (char *)malloc(sizeof(char) * 100);
            value = (char *)malloc(sizeof(char) * 100);
        }
        else if (*ptr!= ',')
        {
            value[strlen(value)] = *ptr;
            ptr++;
        }
    }
    free(key);
    free(value);
}

int main()
{
    char json_str[] = "{\"name\":\"John\",\"age\":30,\"city\":\"New York\"}";
    parseJSON(json_str);
    return 0;
}