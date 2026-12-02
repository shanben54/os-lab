//对fork进程分支进行测试
#include<stdio.h>
#include<unistd.h>
#include<sys/types.h>

int main(){
    int x=100;
    pid_t pid=fork();
    if(pid==0){
        x=200;
        printf("子进程: pid=%d,ppid=%d,x=%d\n",getpid(),getppid(),x);
    }else{
        printf("父进程: pid=%d,子pid=%d,x=%d\n",getpid(),pid,x);
    }
    return 0;
}