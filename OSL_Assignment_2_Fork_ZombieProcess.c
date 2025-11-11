#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int main(){
	pid_t pid;
	
	if((pid=fork())<0){
		printf("Error\n");
		return -1;
	}
	
	else if(pid==0){
	 printf("Child Process id=%d\n",getpid());
	}
	else{
		sleep(10);
		printf("****** parent\n");
		system ("ps -axj | tail");
	}
	return 0;
}


//OUTPUT:
//Child Process id=68657
//****** parent
  // 3299   65886    3337    3337 ?             -1 Sl    1000   0:01 /usr/bin/gnome-text-editor /home/sarthak-darade/OSL 
   //PGMS/OSL_Assignment_2_Fork_Sorting.c
//      2   66715       0       0 ?             -1 I        0   0:00 [kworker/3:1-events]
//      2   67318       0       0 ?             -1 I<       0   0:00 [kworker/u25:0-rb_allocator]
//  65626   68128   68128   68128 pts/1      68656 Ss    1000   0:00 bash
//  68128   68656   68656   68128 pts/1      68656 S+    1000   0:00 ./a.out
//  68656   68657   68656   68128 pts/1      68656 Z+    1000   0:00 [a.out] <defunct>
//    448   68658     448     448 ?             -1 S        0   0:00 (udev-worker)
//  68656   68659   68656   68128 pts/1      68656 S+    1000   0:00 sh -c -- ps -axj | tail
//  68659   68660   68656   68128 pts/1      68656 R+    1000   0:00 ps -axj
//  68659   68661   68656   68128 pts/1      68656 S+    1000   0:00 tail

