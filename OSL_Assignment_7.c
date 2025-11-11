#include <stdio.h>
#include <stdbool.h>

int main()
{
    int P, R;

    printf("Enter number of processes: ");
    scanf("%d", &P);
    printf("Enter number of resources: ");
    scanf("%d", &R);

    int available[R], max[P][R], allocation[P][R];

    printf("\nEnter available resource: \n");
    for (int i = 0; i < R; i++)
    {
        scanf("%d", &available[i]);
    }

    for (int i = 0; i < P; i++)
    {
        for (int j = 0; j < R; j++)
        {
            printf("Max for P%d, R%d: ", i, j);
            scanf("%d", &max[i][j]);
        }
    }

    for (int i = 0; i < P; i++)
    {
        for (int j = 0; j < R; j++)
        {
            printf("Allocated for P%d, R%d: ", i, j);
            scanf("%d", &allocation[i][j]);
        }
    }

    int need[P][R];

    for (int i = 0; i < P; i++)
    {
        for (int j = 0; j < R; j++)
        {
            need[i][j] = max[i][j] - allocation[i][j];
        }
    }

    bool finished[P];
    int safeSequence[P];
    int count = 0;

    int work[R];
    for (int i = 0; i < R; i++)
    {
        work[i] = available[i];
    }

    for (int i = 0; i < P; i++)
    {
        finished[i] = false;
    }

    while (count < P)
    {
        bool found = false;
        for (int i = 0; i < P; i++)
        {
            if (finished[i] == false)
            {
                bool canAllocate = true;
                for (int j = 0; j < R; j++)
                {
                    if (need[i][j] > work[j])
                    {
                        canAllocate = false;
                        break;
                    }
                }
                if (canAllocate)
                {
                    for (int j = 0; j < R; j++)
                    {
                        work[j] += allocation[i][j];
                    }
                    safeSequence[count++] = i;
                    finished[i] = true;
                    found = true;
                }
            }
        }

        if (!found)
        {
            printf("System is NOT in a safe state.\n");
            return 1;
        }
    }

    printf("\nSystem is in a safe state.\nSafe sequence is: ");
    for (int i = 0; i < P; i++)
    {
        printf("P%d ", safeSequence[i]);
    }
    printf("\n");

    while (true)
    {
        printf("\nEnter resource request:\n");
        int p_id;
        printf("Enter process ID: ");
        scanf("%d", &p_id);

        int request[R];
        printf("Enter requested resources for P%d: ", p_id);
        for (int i = 0; i < R; i++)
        {
            scanf("%d", &request[i]);
        }

        for (int i = 0; i < R; i++)
        {
            if (request[i] > need[p_id][i] || request[i] > available[i])
            {
                printf("\nRequest is invalid or cannot be fulfilled. Denied.\n");
                return 1;
            }
        }

        for (int i = 0; i < R; i++)
        {
            available[i] -= request[i];
            allocation[p_id][i] += request[i];
            need[p_id][i] -= request[i];
        }

        for (int i = 0; i < R; i++)
        {
            work[i] = available[i];
        }
        for (int i = 0; i < P; i++)
        {
            finished[i] = false;
        }
        count = 0;

        while (count < P)
        {
            bool found = false;
            for (int i = 0; i < P; i++)
            {
                if (finished[i] == false)
                {
                    bool canAllocate = true;
                    for (int j = 0; j < R; j++)
                    {
                        if (need[i][j] > work[j])
                        {
                            canAllocate = false;
                            break;
                        }
                    }
                    if (canAllocate)
                    {
                        for (int j = 0; j < R; j++)
                        {
                            work[j] += allocation[i][j];
                        }
                        safeSequence[count++] = i;
                        finished[i] = true;
                        found = true;
                    }
                }
            }
            if (!found)
            {
                break;
            }
        }

        if (count < P)
        {
            printf("\nRequest is denied. Granting this would lead to an unsafe state.\n");
        }
        else
        {
            printf("\nRequest is granted. New safe sequence is: ");
            for (int i = 0; i < P; i++)
            {
                printf("P%d ", safeSequence[i]);
            }
            printf("\n");
        }
    }
    return 0;
}