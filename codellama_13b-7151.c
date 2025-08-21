//Code Llama-13B DATASET v1.0 Category: Database querying ; Style: statistical
void main() {
    // Declare variables
    int i, n, x, y, z;
    float sum_x = 0, sum_y = 0, sum_z = 0;
    float mean_x = 0, mean_y = 0, mean_z = 0;
    float std_dev_x = 0, std_dev_y = 0, std_dev_z = 0;

    // Prompt user for number of data points
    printf("Enter the number of data points: ");
    scanf("%d", &n);

    // Initialize array for storing data
    int data[n][3];

    // Read data points from user
    for (i = 0; i < n; i++) {
        printf("Enter the data point %d: ", i + 1);
        scanf("%d %d %d", &x, &y, &z);
        data[i][0] = x;
        data[i][1] = y;
        data[i][2] = z;
    }

    // Calculate mean and standard deviation
    for (i = 0; i < n; i++) {
        sum_x += data[i][0];
        sum_y += data[i][1];
        sum_z += data[i][2];
    }
    mean_x = sum_x / n;
    mean_y = sum_y / n;
    mean_z = sum_z / n;

    for (i = 0; i < n; i++) {
        std_dev_x += pow(data[i][0] - mean_x, 2);
        std_dev_y += pow(data[i][1] - mean_y, 2);
        std_dev_z += pow(data[i][2] - mean_z, 2);
    }
    std_dev_x = sqrt(std_dev_x / (n - 1));
    std_dev_y = sqrt(std_dev_y / (n - 1));
    std_dev_z = sqrt(std_dev_z / (n - 1));

    // Print results
    printf("Mean of x: %f\n", mean_x);
    printf("Mean of y: %f\n", mean_y);
    printf("Mean of z: %f\n", mean_z);
    printf("Standard deviation of x: %f\n", std_dev_x);
    printf("Standard deviation of y: %f\n", std_dev_y);
    printf("Standard deviation of z: %f\n", std_dev_z);

    return 0;
}