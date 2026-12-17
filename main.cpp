#include <cstddef>
#include <cstdio>
#include <iostream>
#include <sys/mman.h>

int main(){
    const std::size_t PoolSize = 128 * 1024 *1024;

void* pool = mmap(
        nullptr,
        PoolSize,
        PROT_READ | PROT_WRITE,
        MAP_PRIVATE | MAP_ANONYMOUS,
        -1,
        0
    );

    if(pool == MAP_FAILED){
        perror("mmap failed");
        return 1;
    }

    std::cout<<"Memory pool created !\n";
    std::cout<<"Starting position "<<pool<<'\n';

    munmap(pool, PoolSize);
     return 0;
}
