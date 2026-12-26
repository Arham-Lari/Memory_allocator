#include "./memory_pool.h"
#include <cstddef>
#include <limits>
#include <cstdio>
#include <stdexcept>
#include <sys/mman.h>

constexpr size_t ALIGNMENT = alignof(std::max_align_t);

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

void* MemoryPoll::allocated(size_t size){
    //this fuction will move the memory pointer to next empty space
    //
    //the code for searching the free space in memory_pool
    constexpr size_t MIN_BLOCK_SIZE = 16;
    
    Block** prev = &freeList;

    while(*prev != nullptr){

        Block* block = *prev;

        if(block->size >= size + sizeof(Block) + MIN_BLOCK_SIZE){
            char* newAddress = reinterpret_cast<char*>(block + 1) + size;

            Block* newBlock = reinterpret_cast<Block*>(newAddress);

            newBlock->size = block->size - size - sizeof(Block);
            newBlock->next = block->next;

            *prev = newBlock;

            block->size = size;
            block->next = nullptr;
            return block +1;
        }

        prev = &block->next;
    }


    size_t total_size = sizeof(Block) + size;

    if(total_size > capcity - (current - start)){
        return nullptr;
    }

    Block* block = reinterpret_cast<Block*>(current);

    block->size = size;
    block->next = nullptr;

    void* result = block + 1;

    current += total_size;

    return result;

}

MemoryPoll::~MemoryPoll(){
    //deleting the memory allocation

    if(start != nullptr){
        munmap(start, capcity);
    }
}

void MemoryPoll::deallocate(void *ptr){

    if(ptr == nullptr){
       
        return;
    }

    //store the data in block by minusing the extra data of the block
    Block* block = reinterpret_cast<Block*>(static_cast<char*>(ptr) - sizeof(Block));
//added the free block to the freelist
    block->next = freeList;
    freeList = block;
}

size_t MemoryPoll::allinement(size_t size){

    {
        if (size > std::numeric_limits<size_t>::max() - (ALIGNMENT - 1)) {
            throw std::bad_alloc();
        }

        return (size + ALIGNMENT - 1) & ~(ALIGNMENT - 1);
    }
}

