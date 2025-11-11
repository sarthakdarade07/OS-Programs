#include <stdio.h>
int front = -1, rear = -1;
int frames[3];
int frames_size = 3;

int isEmpty()
{
    return front == -1;
}

int isFull()
{
    return (front == 0 && rear == frames_size - 1) || (rear + 1 == front);
}

void insert(int data)
{
    if (isFull())
    {
        printf("Queue is full\n");
        return;
    }

    if (front == -1)
        front = 0;

    rear = (rear + 1) % frames_size;
    frames[rear] = data;
}

int dequeue()
{
    if (isEmpty())
    {
        printf("Queue is empty\n");
        return -1;
    }

    int val = frames[front];
    if (front == rear)
    {
        front = rear = -1;
    }
    else
    {
        front = (front + 1) % frames_size;
    }
    return val;
}

void PrintFrames()
{

    for (int k = 0; k < frames_size; k++)
    {
        printf("%d ", frames[k]);
    }
}

void FIFO(int pages_array[], int n)
{

    int faultPageCount = 0;

    printf("Page Replacement:FIFO\n");
    for (int i = 0; i < n; i++)
    {
        int isPresent = 0;
        for (int j = 0; j < frames_size; j++)
        {
            if (pages_array[i] == frames[j])
            {
                isPresent = 1;
                break;
            }
        }

        if (isPresent == 0)
        {
            faultPageCount++;
            if (isFull() == 0)
            {
                insert(pages_array[i]);
            }
            else
            {
                dequeue();
                insert(pages_array[i]);
            }
        }

        // Printing Frames
        PrintFrames();

        if (isPresent == 0)
            printf("-->page fault");
        printf("\n");
    }

    // Print Page fault Count
    printf("Page Fault count: %d \n", faultPageCount);
}

void LRU(int pages_array[], int n)
{
    int faultPageCount = 0;
    int time[3] = {0}; // to store last used time of each frame
    int counter = 0;

    printf("Page Replacement: LRU\n");

    for (int i = 0; i < n; i++)
    {
        int page = pages_array[i];
        int isPresent = 0;

        // Check if page is already in frame
        for (int j = 0; j < frames_size; j++)
        {
            if (frames[j] == page)
            {
                isPresent = 1;
                time[j] = ++counter; // update last used time
                break;
            }
        }

        // page fault
        if (isPresent == 0)
        {
            faultPageCount++;

            int emptyIndex = -1;
            // Check for empty frame
            for (int j = 0; j < frames_size; j++)
            {
                if (frames[j] == 0)
                {
                    emptyIndex = j;
                    break;
                }
            }

            // If empty frame found → use it
            if (emptyIndex != -1)
            {
                frames[emptyIndex] = page;
                time[emptyIndex] = ++counter;
            }
            else
            {
                // Find least recently used (min time)
                int lruIndex = 0;
                for (int j = 1; j < frames_size; j++)
                {
                    if (time[j] < time[lruIndex])
                        lruIndex = j;
                }
                frames[lruIndex] = page;
                time[lruIndex] = ++counter;
            }
        }

        // Print frames
        PrintFrames();
        if (isPresent == 0)
            printf("-->page fault");
        printf("\n");
    }

    printf("Page Fault count: %d\n", faultPageCount);
}

int main()
{
    int pages_array[20];
    int n;

    printf("Enter Number of pages:");
    scanf("%d", &n);

    printf("\n Enter pages:");
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &pages_array[i]);
    }

    FIFO(pages_array, n);
    printf("\n");
    LRU(pages_array,n);

    return 0;
}
