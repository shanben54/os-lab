//条件变量测试
#include<iostream>
#include<unistd.h>
#include<pthread.h>

pthread_mutex_t mtx  = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t  cond = PTHREAD_COND_INITIALIZER;
int ready=0;

void* consumer(void* arg){
    pthread_mutex_lock(&mtx);
    //使用while，被唤醒后检查一下条件是否真的都满足了
    while(ready==0){
        pthread_cond_wait(&cond,&mtx);//条件不满足就睡觉，直到被唤醒
    }
    std::cout<<"消费者醒来\n";
    pthread_mutex_unlock(&mtx);
    return NULL;
}

void* producer(void* arg){
    sleep(2);
    pthread_mutex_lock(&mtx);
    ready=1;
    std::cout<<"生产者完成\n";
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mtx);
    return NULL;
}

int main(){
    pthread_t tc,tp;
    pthread_create(&tc,NULL,consumer,NULL);
    pthread_create(&tp,NULL,producer,NULL);
    pthread_join(tc,NULL);
    pthread_join(tp,NULL);
    return 0;
}