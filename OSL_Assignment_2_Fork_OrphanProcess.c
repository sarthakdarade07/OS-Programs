#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int main(){

pid_t num_pid = fork();

	if (num_pid < 0)
	{
		printf("Fork failed.\n");
		return 1;
	}else if( num_pid >0){
	   printf("grandparents's Pid:%d\n",getppid());
	   printf("Parent's Pid:%d\n",getpid());
	     printf("Child's Pid:%d\n",num_pid);
	}
	
	else{
	sleep(10);
	 printf("(Child Process) Child's Pid:%d\n",getpid());
	   printf("Child's Parent's:%d\n",getppid());
	}
return 0;
}
