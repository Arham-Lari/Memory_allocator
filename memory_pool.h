#include <cstddef>

class MemoryPoll{

    public:
        MemoryPoll(std::size_t cap);
        void* allocated(size_t size);
        ~MemoryPoll();


    private:
        char* start;//to store the start of the memory allocation
        char* current; //to store starting position of the empty block
        std::size_t capcity; //to store the size of the memory allocated

};
