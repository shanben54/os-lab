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
        if(!std::getline(std::cin,line)) break;
        if(line=="exit") break;
        std::vector<std::string> word;
        std::istringstream iss(line);
        std::string token;
        while(iss>>token){
            word.push_back(token);
        }
        if(word.empty()) continue;
        pid_t pid;
        pid=fork();
        if(pid==0){
            std::vector<char*> c;
            for(auto& s:word){
            c.push_back(const_cast<char*>(s.c_str()));
            }
            c.push_back(nullptr);
            execvp(c[0],c.data());
            perror("execvp");
            _exit(1);
        }else{
            waitpid(pid,NULL,0);
        }
    }
    return 0;
}