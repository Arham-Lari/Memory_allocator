#include <iostream>
#include "./memory_pool.h"

int main(){

    MemoryPoll pool(1024);

    int* data = static_cast<int*>(pool.allocated(2));

    data[0] = 3;
    data[1] = 5;

    std::cout<<"data in 1 is"<<data[0]<<'\n';
    std::cout<<"data in 2 is"<<data[1]<<'\n';

    return 0;

}
