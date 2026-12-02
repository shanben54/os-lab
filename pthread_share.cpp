#include<stdio.h>
#include<pthread.h>
#include<unistd.h>

int x;

void* work(void* arg){
    x=200;
    return NULL;
}

int main(){
    int c100=0,c200=0;
    for(int i=0;i<1000;i++){
        pthread_t t;
        x=100;
        pthread_create(&t,NULL,work,NULL);
        usleep(1000);
        int v=x;
        if(v==100) c100++; else c200++;
        pthread_join(t,NULL);
    }
    printf("x等于100的次数:%d ,x等于200的次数:%d\n",c100,c200);
    return 0;
}