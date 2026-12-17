
#include <iostream>
#include <sys/mman.h>
#include <unistd.h>

int main() {
    size_t size = 4096;

    char* ptr = static_cast<char*>(
        mmap(nullptr, size,
             PROT_READ | PROT_WRITE,
             MAP_PRIVATE | MAP_ANONYMOUS,
             -1, 0)
    );

    if (ptr == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    std::cout << "Virtual address: "
              << static_cast<void*>(ptr) << '\n';

    std::cout << "Before access. Press Enter...";
    std::cin.get();

    ptr[0] = 'A';

    std::cout << "After access: " << ptr[0] << '\n';

    std::cout << "Press Enter to exit...";
    std::cin.get();

    munmap(ptr, size);
}

