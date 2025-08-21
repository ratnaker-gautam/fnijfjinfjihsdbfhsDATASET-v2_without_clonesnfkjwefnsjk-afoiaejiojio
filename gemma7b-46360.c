//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    char *json_string = "{'name':'John Doe','age':30,'interests':'music,reading,coding'}";
    int json_string_length = strlen(json_string);
    int i = 0;
    int state = 0;
    int key_found = 0;
    int value_found = 0;

    printf("Parsing JSON string:\n%s\n", json_string);

    for (i = 0; i < json_string_length; i++)
    {
        switch (state)
        {
            case 0:
                if (json_string[i] == '{')
                {
                    state = 1;
                }
                break;
            case 1:
                if (json_string[i] == '"')
                {
                    state = 2;
                    key_found = 1;
                }
                break;
            case 2:
                if (json_string[i] == ':')
                {
                    state = 3;
                    value_found = 1;
                }
                break;
            case 3:
                if (json_string[i] == '}')
                {
                    state = 0;
                    printf("Name: %s\n", key_found ? buffer : "Not Found");
                    printf("Age: %s\n", value_found ? buffer : "Not Found");
                    printf("Interests: %s\n", value_found ? buffer : "Not Found");
                }
                else
                {
                    buffer[i - key_found - 1] = json_string[i];
                }
                break;
        }
    }

    return 0;
}