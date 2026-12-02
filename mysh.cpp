//自制迷你shell
#include<iostream>
#include<string>
#include<vector>
#include<unistd.h>
#include<sstream>
#include<cstdio>
#include<sys/wait.h>

int main(){
    while(true){
        std::cout<<"mysh< ";
        std::string line;

        //如果没有输入或者输入"exit"就退出
        if(!std::getline(std::cin,line)) break;
        if(line=="exit") break;

        //将输入的命令按空格分割成多个单词
        std::vector<std::string> word;
        std::istringstream iss(line);
        std::string token;
        while(iss>>token){
            word.push_back(token);
        }
        //如果输入是空格就继续
        if(word.empty()) continue;

        //fork出子进程来执行命令
        pid_t pid;
        pid=fork();
        if(pid==0){
            //execvp只接受char*数组，需要将string转换一下
            std::vector<char*> c;
            for(auto& s:word){//注意是&，不然c_str指向临时变量会悬空
            c.push_back(const_cast<char*>(s.c_str()));
            }
            c.push_back(nullptr);
            execvp(c[0],c.data());//进入execvp执行命令
            //execvp成功不会返回，所以如果走到接下来两行说明出错了，就直接退出子进程
            perror("execvp");//失败打印
            _exit(1);
        }else{
            waitpid(pid,NULL,0);//等待子进程结束
        }
    }
    return 0;
}