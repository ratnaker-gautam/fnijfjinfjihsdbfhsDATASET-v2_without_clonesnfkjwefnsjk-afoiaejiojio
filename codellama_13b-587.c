//Code Llama-13B DATASET v1.0 Category: Binary search trees ; Style: intelligent
void printTree(int arr[], int n)
{
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

void printTreeHelper(int arr[], int n, int i)
{
    if (i < n)
    {
        printTreeHelper(arr, n, 2 * i + 1);
        printf("%d ", arr[i]);
        printTreeHelper(arr, n, 2 * i + 2);
    }
}

void insertNode(int arr[], int n, int key)
{
    if (n < 0)
        return;
    if (arr[n] == key)
        return;
    if (arr[n] > key)
        insertNode(arr, n - 1, key);
    else
        insertNode(arr, n + 1, key);
}

void deleteNode(int arr[], int n, int key)
{
    if (n < 0)
        return;
    if (arr[n] == key)
    {
        arr[n] = arr[n + 1];
        deleteNode(arr, n + 1, key);
    }
    else
    {
        deleteNode(arr, n - 1, key);
        deleteNode(arr, n + 1, key);
    }
}

void main()
{
    int arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    int n = sizeof(arr) / sizeof(arr[0]);
    printTree(arr, n);
    insertNode(arr, n, 10);
    printTree(arr, n);
    deleteNode(arr, n, 10);
    printTree(arr, n);
}