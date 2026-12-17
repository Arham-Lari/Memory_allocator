#include "./memory_pool.h"
#include <cstddef>
#include <cstdio>
#include <stdexcept>
#include <sys/mman.h>

MemoryPoll::MemoryPoll(std::size_t cap){
   
    capcity = cap;

    start = static_cast<char*>(
            mmap(nullptr, capcity, PROT_READ|PROT_WRITE, MAP_ANONYMOUS|MAP_PRIVATE, -1, 0)
            );

    if(start == MAP_FAILED){
        start = nullptr;
        throw std::runtime_error("mmap failed");
    }

    current = start;
}
