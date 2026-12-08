//迷你网络服务器，连接监听一个端口
//每次有新的连接都专门开个线程来监听这个线程，缺点是连接多的话有过多线程会浪费栈内存
#include<cstdio>
#include<cstring>
#include<unistd.h>
#include<sys/socket.h>
#include<pthread.h>
#include<netinet/in.h>

//新开一个线程来处理这个连接
void* handle_client(void* arg){
    int client_fd=*(int*)arg;
    delete (int*)arg;//释放内存
    int n;
    char buf[1024];
    while((n=recv(client_fd,buf,sizeof(buf),0))>0){
        send(client_fd,buf,n,0);//打印输入的内容
    }
    close(client_fd);
    return NULL;
}

int main(){
    int server_fd=socket(AF_INET,SOCK_STREAM,0);//开电话机

    struct sockaddr_in addr;
    memset(&addr,0,sizeof(addr));
    addr.sin_family=AF_INET;
    addr.sin_addr.s_addr=INADDR_ANY;
    addr.sin_port=htons(8888);

    bind(server_fd,(struct sockaddr*)&addr,sizeof(addr));
    listen(server_fd,5);//开始监听
    printf("服务器启动,监听8888\n");

    while(1){
        int client_fd=accept(server_fd,NULL,NULL);//没有接收到新连接就睡觉
        //对于新连接的fd先开个内存来储存，因为如果短时间内有很多个连接，都用一个变量，有可能在子线程里client_fd还没解引用就被新的覆盖了
        int* p=new int(client_fd);
        pthread_t t;
        pthread_create(&t,NULL,handle_client,p);//开辟新线程负责这个连接
        pthread_detach(t);
    }
    return 0;
}