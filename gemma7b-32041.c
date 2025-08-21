//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char json_string[] = "{ 'name': 'John Doe', 'age': 30, 'interests': ['music', 'reading', 'coding'] }";
    int i = 0;
    int quotes = 0;
    int comma = 0;
    int key_found = 0;
    char key[20];
    char value[20];

    printf("Preparing to parse the JSON...\n");

    for (i = 0; i < strlen(json_string); i++)
    {
        if (quotes == 0 && json_string[i] == '"')
        {
            quotes++;
        }
        else if (comma == 0 && json_string[i] == ',')
        {
            comma++;
        }
        else if (key_found == 0 && json_string[i] == ':')
        {
            key_found = 1;
            strcpy(key, "");
            i++;
            while (json_string[i] != '"')
            {
                key[i - 1] = json_string[i];
                i++;
            }
            key[i - 1] = '\0';
            strcpy(value, "");
            i++;
            while (json_string[i] != ',')
            {
                value[i - 1] = json_string[i];
                i++;
            }
            value[i - 1] = '\0';
            printf("Key: %s, Value: %s\n", key, value);
            key_found = 0;
        }
    }

    printf("JSON parsing complete.\n");

    return 0;
}