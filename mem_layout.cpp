//进程空间地址布局
#include<cstdio>
#include<cstdlib>

int global_init=1;
int global_uninit;

int main(){
    static int s=2;
    int local=3;
    int* heap=(int*)malloc(sizeof(int));

    printf("代码段:main  %p\n",(void*)main);//写的代码
    printf("数据段:  %p\n",&global_init);//初始化的全局/静态变量
    printf("BSS:   %p\n",&global_uninit);//未初始化的全局/静态变量
    printf("数据段:  %p\n",&s);//初始化的全局/静态变量
    printf("堆:      %p\n",heap);//堆内存，malloc出来的
    printf("栈:      %p\n",&local);//栈内存，普通局部变量

    return 0;
}