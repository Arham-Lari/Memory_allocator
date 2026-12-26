#include <cstddef>

class MemoryPoll{

    public:
        MemoryPoll(std::size_t cap);

        void* allocated(size_t size);
        void deallocate(void* ptr);
        size_t allinement(size_t);

        ~MemoryPoll();


    private:
        char* start;//to store the start of the memory allocation
        char* current; //to store starting position of the empty block
        std::size_t capcity; //to store the size of the memory allocated

        struct Block{
            size_t size;//store the size of each block
            Block* next;//store the pointer location of block
        };

        Block* freeList = nullptr;

};
