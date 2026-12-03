//mmap共享内存测试
#include<iostream>
#include<unistd.h>
#include<sys/types.h>
#include<sys/mman.h>
#include<sys/wait.h>

int main(){
    int *shared = (int*)mmap(
        NULL, sizeof(int), 
        PROT_READ | PROT_WRITE, 
        MAP_SHARED | MAP_ANONYMOUS,        
        -1, 0  
    );
    *shared=100;
    pid_t t=fork();
    if(t==0){
        *shared=200;
        _exit(0);
    }else{
        waitpid(t,NULL,0);
        std::cout<<*shared<<std::endl;
    }
    return 0;
}