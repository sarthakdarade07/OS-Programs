#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int main()
{
	int arr[10];
	int n;

	printf("Enter no of elements:");
	scanf("%d", &n);

	printf("Enter %d numbers:\n", n);
	for (int i = 0; i < n; i++)
	{
		scanf("%d", &arr[i]);
	}

	pid_t num_pid = fork();

	if (num_pid < 0)
	{
		printf("Fork failed.\n");
		return 1;
	}
	
	else if (num_pid != 0)
	{
		for (int i = 0; i < n - 1; i++)
		{
			for (int j = 0; j < n - i - 1; j++)
			{
				if (arr[j] > arr[j + 1])
				{
					int temp = arr[j];
					arr[j] = arr[j + 1];
					arr[j + 1] = temp;
				}
			}
		}

		printf("\n (Parent Process) Ascending Order:\n");
		for (int i = 0; i < n; i++)
		{
			printf("%d\t", arr[i]);
		}
		printf("\n");
	}
	else
	{

		for (int i = 0; i < n - 1; i++)
		{
			for (int j = 0; j < n - i - 1; j++)
			{
				if (arr[j] < arr[j + 1])
				{
					int temp = arr[j];
					arr[j] = arr[j + 1];
					arr[j + 1] = temp;
				}
			}
		}

		printf("\n (Child Process)Descending Order:\n");
		for (int i = 0; i < n; i++)
		{
			printf("%d\t", arr[i]);
		}
		printf("\n");
	}

	return 0;
}
