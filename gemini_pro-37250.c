//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: mathematical
#define ROBOT_SPEED_KMPH 10  // 10 kilometers per hour robot speed
#define ROBOT_TURN_RADIUS_METERS 2  // 2 meters robot turning radius
#define PI 3.14159265358979323846  // Mathematical constant

typedef struct {
    double x;  // Robot's x-coordinate
    double y;  // Robot's y-coordinate
    double theta;  // Robot's orientation in radians
} RobotState;

void translateRobot(RobotState* robot, double dx, double dy) {
    robot->x += dx;
    robot->y += dy;
}

void rotateRobot(RobotState* robot, double dtheta) {
    robot->theta += dtheta;
}

void moveRobotForward(RobotState* robot, double distance) {
    double dx = distance * cos(robot->theta);
    double dy = distance * sin(robot->theta);
    translateRobot(robot, dx, dy);
}

void moveRobotBackward(RobotState* robot, double distance) {
    moveRobotForward(robot, -distance);
}

void turnRobotLeft(RobotState* robot, double angle) {
    rotateRobot(robot, -angle);
}

void turnRobotRight(RobotState* robot, double angle) {
    rotateRobot(robot, angle);
}

void moveRobotInCircle(RobotState* robot, double radius, double angle) {
    double arc_length = radius * angle;
    double dx = arc_length * cos(robot->theta + angle / 2);
    double dy = arc_length * sin(robot->theta + angle / 2);
    translateRobot(robot, dx, dy);
    rotateRobot(robot, angle);
}

int main() {
    RobotState robot = {0, 0, 0};  // Initial robot state

    // Move the robot forward for 10 meters
    moveRobotForward(&robot, 10);

    // Turn the robot left by 90 degrees
    turnRobotLeft(&robot, PI / 2);

    // Move the robot in a circle with radius of 2 meters for 90 degrees
    moveRobotInCircle(&robot, 2, PI / 2);

    // Turn the robot right by 45 degrees
    turnRobotRight(&robot, PI / 4);

    // Move the robot backward for 5 meters
    moveRobotBackward(&robot, 5);

    // Print the final robot state
    printf("Robot's final position: (%.2f, %.2f)\n", robot.x, robot.y);
    printf("Robot's final orientation: %.2f degrees\n", robot.theta * 180 / PI);

    return 0;
}