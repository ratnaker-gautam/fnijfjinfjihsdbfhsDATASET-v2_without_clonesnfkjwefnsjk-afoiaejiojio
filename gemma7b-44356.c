//Gemma-7B DATASET v1.0 Category: Building a XML Parser ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 256

int main()
{
    char buffer[MAX_BUFFER_SIZE] = "";
    char *xml_data = "<book><title>The Lord of the Flies</title><author>William Golding</author></book>";

    // Parse the XML data
    int xml_data_length = strlen(xml_data);
    int i = 0;
    int state = 0; // 0: outside, 1: inside tag, 2: attribute
    char current_tag[MAX_BUFFER_SIZE] = "";
    char current_attribute[MAX_BUFFER_SIZE] = "";

    for (i = 0; i < xml_data_length; i++)
    {
        switch (state)
        {
            case 0:
                if (xml_data[i] == '<')
                {
                    state = 1;
                    current_tag[0] = xml_data[i];
                }
                break;
            case 1:
                if (xml_data[i] == '>')
                {
                    state = 0;
                    current_tag[0] = '\0';
                    printf("Tag: %s\n", current_tag);
                }
                else
                {
                    current_tag[i - 1] = xml_data[i];
                }
                break;
            case 2:
                if (xml_data[i] == '"')
                {
                    state = 0;
                    current_attribute[0] = '\0';
                    printf("Attribute: %s\n", current_attribute);
                }
                else
                {
                    current_attribute[i - 1] = xml_data[i];
                }
                break;
        }
    }

    return 0;
}