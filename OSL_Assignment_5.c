#include<stdio.h>
#include<unistd.h>
#include <sys/types.h>

int main(){

    int filedesc[2];
    char str[100];
    pipe(filedesc);

    pid_t id;
    id=fork();
    //parent part
    if(id>0){
       printf("Enter string:");
       close(filedesc[0]);
       fgets(str,sizeof(str),stdin);
       write(filedesc[1],str,sizeof(str));
     
    }
    //child part
    else if(id==0){
        char temp[100];
        close(filedesc[1]);
        read(filedesc[0],temp,sizeof(temp));
        printf("Child is reading.. \n");
        printf("string= %s \n",temp);
    }
    //fork failed
    else{
        printf("fork failed..\n");
    }
    return 0;
}