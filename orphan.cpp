//孤儿进程测试
#include<iostream>
#include<unistd.h>
#include<sys/types.h>

int main(){
    pid_t t;
    t=fork();
    if(t==0){
        sleep(16);
        std::cout<<"父进程:"<<getppid()<<std::endl;
    }else{
        _exit(0);
    }
    return 0;
}