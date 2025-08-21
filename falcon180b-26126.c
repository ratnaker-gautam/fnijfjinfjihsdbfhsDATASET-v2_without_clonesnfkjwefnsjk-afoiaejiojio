//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SAMPLES 1000
#define SAMPLE_INTERVAL 1 //seconds

int main() {
    int i, j, index = 0;
    float temperature[MAX_SAMPLES];
    time_t start_time, end_time;
    struct tm *start_tm, *end_tm;
    FILE *fp;

    //initialize temperature array
    for(i=0; i<MAX_SAMPLES; i++) {
        temperature[i] = 0;
    }

    //get current time
    time(&start_time);
    start_tm = localtime(&start_time);

    //start sampling temperature
    for(i=0; i<MAX_SAMPLES; i++) {
        temperature[i] = rand() % 40 + 20; //simulate random temperature between 20-60 degrees Celsius
        printf("Current temperature: %.2f C\n", temperature[i]);
        fflush(stdout);
        sleep(SAMPLE_INTERVAL);
    }

    //get end time
    time(&end_time);
    end_tm = localtime(&end_time);

    //calculate total sampling time
    int total_seconds = difftime(end_time, start_time);
    int total_minutes = total_seconds / 60;
    int total_hours = total_minutes / 60;
    int remaining_minutes = total_minutes % 60;

    //print sampling duration
    printf("\nSampling completed in %d hour(s), %d minute(s), and %d second(s).\n", total_hours, remaining_minutes, total_seconds % 60);

    //save temperature data to file
    fp = fopen("temperature_data.txt", "w");
    if(fp!= NULL) {
        fprintf(fp, "Temperature Data (Celsius)\n");
        fprintf(fp, "-----------------------\n");
        for(i=0; i<MAX_SAMPLES; i++) {
            fprintf(fp, "Sample %d: %.2f C\n", i+1, temperature[i]);
        }
        fclose(fp);
        printf("Temperature data saved to file.\n");
    } else {
        printf("Error: Unable to save temperature data to file.\n");
    }

    return 0;
}