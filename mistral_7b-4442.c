//MISTRAL-7B DATASET v1.0 Category: Robot movement control ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define SERIAL_PORT "/dev/ttyACM0"
#define BAUDRATE B115200

typedef struct {
    float x;
    float y;
    float angle;
} Position;

struct termios oldsettings, newsettings;
int fd;

void stopRobot() {
    write(fd, "0\r", 2);
}

void setMotorPower(int motor, float power) {
    char command[5];
    char powerStr[5];

    if (power > 0) {
        strcpy(powerStr, "+");
        power = fabs(power);
    } else {
        strcpy(powerStr, "-");
        power = fabs(power) * -1;
    }

    sprintf(command, "%s%d%s%s%d\r", "M", motor, powerStr, "%.", (int) (log10(power)+1), (int) round(power*10));
    write(fd, command, strlen(command));
}

void moveToPosition(Position position) {
    float angleError = 0;
    float distanceError = 0;
    float kpAngle = 0.1;
    float kpDistance = 0.1;
    float dt = 0.01;

    while (distanceError > 0.1 || angleError > 0.1) {
        read(fd, &position.angle, sizeof(position.angle));
        angleError = position.angle - 90;

        read(fd, &position.x, sizeof(position.x));
        read(fd, &position.y, sizeof(position.y));

        distanceError = sqrt(pow(position.x - 0, 2) + pow(position.y - 0, 2));

        setMotorPower(1, kpAngle * angleError);
        setMotorPower(2, kpDistance * distanceError);

        usleep(100000);
    }
}

int main(void) {
    fd = open(SERIAL_PORT, O_RDWR | O_NOCTTY);

    tcgetattr(fd, &oldsettings);
    newsettings = oldsettings;

    cfsetispeed(&newsettings, BAUDRATE);
    cfsetospeed(&newsettings, BAUDRATE);

    newsettings.c_cflag |= CS8;
    newsettings.c_cflag &= ~PARENB;

    tcsetattr(fd, TCSANOW, &newsettings);

    stopRobot();

    Position targetPosition = {0, 0, 0};

    targetPosition.x = 5;
    targetPosition.y = 5;

    moveToPosition(targetPosition);

    close(fd);

    return EXIT_SUCCESS;
}