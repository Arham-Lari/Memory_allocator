#include <iostream>
#include "./memory_pool.h"

int main(){

    MemoryPoll pool(1024);

    void* a = pool.allocated(40);
    void* b = pool.allocated(100);

    std::cout<<"address of b:"<<b<<"\n";

    pool.deallocate(b);

    void* d = pool.allocated(10);

    std::cout<<"address of d:"<<d<<"\n";


    return 0;

}
