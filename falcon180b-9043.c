//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LENGTH 100

struct date_format {
    char *format;
    int length;
};

struct date_format formats[] = {
    {"%m/%d/%Y", 10},
    {"%d/%m/%Y", 10},
    {"%Y/%m/%d", 10},
    {"%B %d, %Y", 16},
    {"%A, %B %d, %Y", 21},
    {"%A, %B %d %Y", 20},
    {"%d %B %Y", 13},
    {"%B %d, %Y", 16},
    {"%m/%d/%y", 9},
    {"%d/%m/%y", 9},
    {"%Y/%m/%d", 10},
    {"%B %d, %Y", 16},
    {"%A, %B %d, %Y", 21},
    {"%A, %B %d %Y", 20}
};

int main() {
    char input_date[MAX_LENGTH];
    struct tm date_time;
    int length;
    int i;

    printf("Enter a date in the format of'mm/dd/yyyy': ");
    fgets(input_date, MAX_LENGTH, stdin);
    input_date[strcspn(input_date, "\n")] = '\0';

    //Loop through all the formats and try to match the input date
    for(i=0; i<sizeof(formats)/sizeof(struct date_format); i++) {
        length = strlen(formats[i].format);
        if(strncmp(input_date, formats[i].format, length) == 0) {
            //If format matches, convert input date to struct tm format
            strptime(input_date, formats[i].format, &date_time);

            //Print the date in the desired format
            printf("Date: %s\n", asctime(&date_time));
            break;
        }
    }
    return 0;
}