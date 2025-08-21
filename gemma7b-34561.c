//Gemma-7B DATASET v1.0 Category: Building a XML Parser ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE] = "";
    char* xml_data = "<root><child1>This is a child element.</child1><child2>Another child element.</child2></root>";
    int xml_data_len = strlen(xml_data);

    // Parse XML data
    int state = 0;
    int i = 0;
    for (i = 0; i < xml_data_len; i++)
    {
        switch (state)
        {
            case 0:
                if (xml_data[i] == '<')
                {
                    state = 1;
                }
                break;
            case 1:
                if (xml_data[i] == '>')
                {
                    state = 0;
                    printf("Element name: %s\n", buffer);
                    memset(buffer, 0, MAX_BUFFER_SIZE);
                }
                else
                {
                    memcpy(buffer, &xml_data[i], 1);
                }
                break;
            case 2:
                if (xml_data[i] == '>' || xml_data[i] == '/')
                {
                    state = 0;
                    printf("Element value: %s\n", buffer);
                    memset(buffer, 0, MAX_BUFFER_SIZE);
                }
                else
                {
                    memcpy(buffer, &xml_data[i], 1);
                }
                break;
        }

        // Store character in buffer
        memcpy(buffer, &xml_data[i], 1);
    }

    return 0;
}