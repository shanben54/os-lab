//虚拟内存测试
//父子进程的同一个变量的虚拟内存是一样的，但是页表是不一样的，虚拟内存+页表最终计算出物理内存
#include<cstdio>
#include<unistd.h>
#include<sys/wait.h>

int main(){
    int x=100;
    pid_t pid;
    pid=fork();
    if(pid==0){
        x=200;
        printf("子进程： %p\n",&x);
        _exit(0);
    }else{
        waitpid(pid,NULL,0);
        printf("父进程: %p\n",&x);
    }
    return 0;
}