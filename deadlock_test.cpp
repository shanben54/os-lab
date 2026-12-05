//死锁测试
//ab分别拿到两把锁，却都在等对方释放锁，最终就会卡住
#include<iostream>
#include<pthread.h>
#include<unistd.h>

pthread_mutex_t m1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t m2 = PTHREAD_MUTEX_INITIALIZER;

void* threadA(void* arg){
    pthread_mutex_lock(&m1);
    sleep(1);//让b先拿到另一把锁
    pthread_mutex_lock(&m2);
    std::cout<<"A拿到两把锁\n";
    pthread_mutex_unlock(&m1);
    pthread_mutex_unlock(&m2);
    return NULL;
}

void* threadB(void* arg){
    pthread_mutex_lock(&m2);
    sleep(1);
    pthread_mutex_lock(&m1);
    std::cout<<"B拿到两把锁\n";
    return NULL;
}

int main(){
    pthread_t ta,tb;
    pthread_create(&ta,NULL,threadA,NULL);
    pthread_create(&tb,NULL,threadB,NULL);
    pthread_join(ta,NULL);
    pthread_join(tb,NULL);
    return 0;
}