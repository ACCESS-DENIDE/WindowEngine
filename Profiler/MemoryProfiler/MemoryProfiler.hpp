#ifndef MEMORY_PROFILER_H
#define MEMORY_PROFILER_H



#ifndef DEEP_MEMORY_PROFILING
#define STORE_PTR_DATA false
#else
#define STORE_PTR_DATA true
#endif

#include <stdlib.h>
#include <new>
namespace ACD
{
    struct MemoryMeta
    {
        char const* tag;
        size_t size;
        bool is_tagged;
    };
    
    class Chain
    {
        private:
            Chain *next;
            Chain *prev;
            Chain *last;
            Chain* top;

            void* pointer;
            ACD::MemoryMeta meta_data;

            bool is_top;

            void UpdateLast(Chain* caller, Chain* new_last);

        public:
            Chain();
            void Add(void* ptr, char const* tag, size_t size, bool is_tagged, unsigned int new_id=0);
            void Remove(void* ptr, bool flag=true);
            size_t GetSize(void* ptr, bool flag=true);
            void GetData(char const** name_holder=nullptr, size_t* size_holder=nullptr, void** ptr_holder=nullptr);
            Chain* GetNext();
            bool IsValid();
            ~Chain();
    };
    Chain* GetAllocatedPointers();
    size_t GetAllocatedSize();

}


//Tagged pointers
void* operator new(size_t size, char const* label);
void* operator new [](size_t size, char const* label);

//Default pointers
void* operator new(std::size_t size);
void* operator new[](std::size_t size);
 
//Cleaners
void operator delete(void* ptr) noexcept;
void operator delete[](void* ptr) noexcept;





#endif