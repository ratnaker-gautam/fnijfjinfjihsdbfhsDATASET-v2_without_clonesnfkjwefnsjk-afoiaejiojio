//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>

#define NMEA_BUF_LEN 1024

static int nmea_fd;
static char nmea_buf[NMEA_BUF_LEN];
static int nmea_buf_len;
static int gpgga_valid;
static double latitude;
static double longitude;

static void parse_gpgga(char *buf)
{
        char *p;

        if (buf[0] != '$' || strncmp(buf + 3, "GPGGA", 5) != 0)
                return;

        p = strchr(buf, ',');
        if (p == NULL)
                return;

        p++;
        latitude = atof(p);

        p = strchr(p, ',');
        if (p == NULL)
                return;

        p++;
        if (*p == 'S')
                latitude = -latitude;

        p = strchr(p, ',');
        if (p == NULL)
                return;

        p++;
        longitude = atof(p);

        p = strchr(p, ',');
        if (p == NULL)
                return;

        p++;
        if (*p == 'W')
                longitude = -longitude;

        gpgga_valid = 1;
}

static void *gps_thread(void *arg)
{
        int cnt;

        while (1) {
                cnt = read(nmea_fd, nmea_buf, NMEA_BUF_LEN - 1);
                if (cnt <= 0)
                        continue;

                nmea_buf[cnt] = '\0';
                nmea_buf_len = cnt;

                parse_gpgga(nmea_buf);
        }

        return NULL;
}

static int init_gps()
{
        struct termios tio;
        pthread_t tid;

        nmea_fd = open("/dev/ttyUSB0", O_RDONLY | O_NOCTTY);
        if (nmea_fd < 0)
                return -1;

        tcgetattr(nmea_fd, &tio);
        cfsetispeed(&tio, B115200);
        cfsetospeed(&tio, B115200);
        tio.c_cflag |= (CLOCAL | CREAD);
        tio.c_cflag &= ~PARENB;
        tio.c_cflag &= ~CSTOPB;
        tio.c_cflag &= ~CSIZE;
        tio.c_cflag |= CS8;
        tcsetattr(nmea_fd, TCSANOW, &tio);

        pthread_create(&tid, NULL, gps_thread, NULL);

        return 0;
}

int main(int argc, char *argv[])
{
        double lat, lon;

        if (init_gps() < 0) {
                fprintf(stderr, "Failed to initialize GPS\n");
                return -1;
        }

        while (1) {
                usleep(100000);

                if (!gpgga_valid)
                        continue;

                lat = latitude;
                lon = longitude;

                printf("Latitude: %f\n", lat);
                printf("Longitude: %f\n", lon);
        }

        return 0;
}