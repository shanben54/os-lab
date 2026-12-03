//僵尸进程的测试
#include<iostream>
#include<unistd.h>
#include<sys/types.h>

int main(){
    pid_t t;
    t=fork();
    if(t==0){
        std::cout<<"子进程\n";
        _exit(0);
    }else{
        sleep(30);
    }
    return 0;
}