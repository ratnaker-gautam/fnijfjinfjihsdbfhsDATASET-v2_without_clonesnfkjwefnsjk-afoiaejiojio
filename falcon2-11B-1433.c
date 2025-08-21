//Falcon2-11B DATASET v1.0 Category: Temperature monitor ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int main(int argc, char *argv[]) {
    int fd, temp_file, result;
    float temp;
    char buffer[100];
    
    if (argc!= 2) {
        printf("Usage: %s <temperature_file>\n", argv[0]);
        return 1;
    }
    
    temp_file = open(argv[1], O_RDONLY);
    if (temp_file == -1) {
        perror("Failed to open temperature file");
        return 1;
    }
    
    fd = open("/dev/ttyS0", O_RDWR);
    if (fd == -1) {
        perror("Failed to open serial port");
        return 1;
    }
    
    while (1) {
        result = read(fd, buffer, 100);
        if (result == -1) {
            perror("Failed to read serial port");
            break;
        }
        
        temp = atof(buffer);
        printf("%f\n", temp);
        
        if (write(temp_file, &temp, sizeof(temp)) == -1) {
            perror("Failed to write to temperature file");
            break;
        }
        
        sleep(5);
    }
    
    close(fd);
    close(temp_file);
    
    return 0;
}