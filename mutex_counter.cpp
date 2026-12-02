//测试竞态和锁
#include<stdio.h>
#include<pthread.h>

long count=0;
pthread_mutex_t lock=PTHREAD_MUTEX_INITIALIZER;

void* work(void* arg){
    for(int i=0;i<1000000;i++){
        pthread_mutex_lock(&lock);
        count++;
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int main(){
    pthread_t t1,t2;
    pthread_create(&t1,NULL,work,NULL);
    pthread_create(&t2,NULL,work,NULL);
    pthread_join(t1,NULL);
    pthread_join(t2,NULL);
    printf("count=(理论上2000000)%ld\n",count);//没有锁会竞态导致count偏小
    return 0;
}