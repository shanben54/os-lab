//signal信号通信
#include<iostream>
#include<signal.h>

void handler(int sig){
    std::cout<<"收到信号，我不退出\n";
}

int main(){
    signal(SIGINT,handler);//捕获信号
    signal(SIGKILL, handler);
    while(1){
        std::cout<<"运行中\n";
        sleep(1);
    }
    return 0;
}