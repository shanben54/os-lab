//匿名管道测试，进程间通信
#include<iostream>
#include<unistd.h>
#include<sys/types.h>

int main(){
    pid_t t;
    int fd[2];
    pipe(fd);
    t=fork();
    if(t==0){
        close(fd[0]);
        sleep(6);
        write(fd[1],"hello from child",16);
        close(fd[1]);
    }else{
        close(fd[1]);//先关写端，不然read检测到还有写端会卡着等待
        char buf[100]={0};
        int n=read(fd[0],buf,sizeof(buf)-1);
        std::cout<<"收到信息:  "<<buf<<std::endl;
        close(fd[0]);
    }
    return 0;
}