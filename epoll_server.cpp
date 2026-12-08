//使用epoll来实现服务器
//只需要使用一个线程来监听，每当有新的fd信号就唤醒主线程来处理，不用每个fd都分一个线程来监听，让内核来监听
#include<cstdio>
#include<unistd.h>
#include<cstring>
#include<sys/socket.h>
#include<netinet/in.h>
#include<sys/epoll.h>

int main(){
    //socket监听建立
    int server_fd=socket(AF_INET,SOCK_STREAM,0);
    struct sockaddr_in addr;
    memset(&addr,0,sizeof(addr));
    addr.sin_family=AF_INET;
    addr.sin_addr.s_addr=INADDR_ANY;
    addr.sin_port=htons(8888);
    bind(server_fd,(struct sockaddr*)&addr,sizeof(addr));
    listen(server_fd,5);
    
    //epoll注册，将socket监听fd注册进去
    int epfd=epoll_create1(0);//创建epoll
    struct epoll_event ev;
    ev.events=EPOLLIN;
    ev.data.fd=server_fd;//盯这个fd
    epoll_ctl(epfd,EPOLL_CTL_ADD,server_fd,&ev);//注册
    
    //就绪的fd队列
    struct epoll_event events[64];
    
    while(1){
        int n=epoll_wait(epfd,events,64,-1);//有就绪fd才唤醒线程

        for(int i=0;i<n;i++){//依次处理
            int fd=events[i].data.fd;//待处理的fd

            if(fd==server_fd){//如果是server_fd说明有新连接
                int client_fd=accept(server_fd,NULL,NULL);//接收新连接
                ev.events=EPOLLIN;
                ev.data.fd=client_fd;
                epoll_ctl(epfd,EPOLL_CTL_ADD,client_fd,&ev);//注册新连接
            }else{//已注册的fd有信号
                char buf[1024];
                int m=recv(fd,buf,sizeof(buf),0);
                if(m>0){
                    send(fd,buf,m,0);
                }else{//旧连接已退出
                    epoll_ctl(epfd,EPOLL_CTL_DEL,fd,NULL);
                    close(fd);
                }
            }
        }
    }
    return 0;
}