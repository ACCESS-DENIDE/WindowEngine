#ifndef MEMORY_PROFILER_H
#define MEMORY_PROFILER_H

#define DEEP_MEMORY_PROFILING
//#define DISABLE_SPECIAL_ALLOCATORS


#ifndef DEEP_MEMORY_PROFILING
#define STORE_PTR_DATA false
#else
#define STORE_PTR_DATA true
#endif

#include <stdlib.h>
#include <cstring>
#include <new>
#include "../../SimpleLogger/SimpleLogger.hpp"
/**
 * @brief Default namespace for all projects by Access_Denied
 *
 */
namespace ACD
{
    /**
     * @brief Namespace for all custom memory things
     *
     */
    namespace MemoryProfiler{
        /**
         * @brief internal class for depp memory mesurements
         *
         */
        class MemoryChain
        {
        private:
            struct MemoryMeta
            {
                char const* tag;
                size_t size;
                bool is_tagged;
            };

            MemoryChain *next;
            MemoryChain *prev;
            MemoryChain *last;
            MemoryChain* top;

            void* pointer;
            MemoryMeta meta_data;

            bool is_top;

        public:

            /**
             * @brief default constructor
             *
             * @warning This class is not expected to be called manualy
             */
            MemoryChain();

            /**
             * @brief store information about allocated memory
             *
             * @param[in] ptr allocated memory pointer
             * @param[in] tag display tag for allocated memory
             * @param[in] size allocated memory size (Bytes)
             * @param[in] is_tagged true if tag provided, false otherwise
             *
             * @details Appends new allocated memory to memory chain. Allow user to detect allocated blocks by tag
             *
             * @warning This function should be used only if you override new/delete
             */
            void Add(void* const ptr, char const* const tag, size_t size, const bool is_tagged);

            /**
             * @brief Removes deallocated memory from memory chain
             *
             * @param[in] ptr Deallocated pointer
             * @param[in] flag True if called externaly, false otherwise
             *
             * @details Removes info about poiner from chain
             *
             * @warning This function should be used only if you override new/delete
             */
            void Remove(void* const ptr, const bool flag=true);

            /**
             * @brief Allow user to get info about pointer
             *
             * @param[out] name_holder ptr to tag container
             * @param[out] size_holder ptr to size name_holder
             * @param[out] ptr_holder ptr to ptr name_holder
             *
             * @details Provides information about current chain segment through pointers
             *
             * @warning It's not safe to use ptr_holder other than printing info
             */
            void GetData(const char**const name_holder = nullptr, size_t*const size_holder = nullptr, void**const ptr_holder = nullptr) const;

            /**
             * @brief Returns next chain segment
             *
             * @return ACD::MemoryProfiler::MemoryChain* (Pointer to next chain segment)
             */
            MemoryChain* GetNext() const;

            /**
             * @brief Check, if you can get more GetData
             *
             * @return bool (true if next segment contains data, false otherwise)
             */
            bool IsValid() const;
            ~MemoryChain();
        };

        /**
         * @brief Provide begin of Allocated memory chain
         *
         * @return ACD::MemoryProfiler::MemoryChain* (Reference to the first segment (nullptr if deep profiling is disabled))
         *
         * @warning You need to enable deep memory profiling with "DEEP_MEMORY_PROFILING" define (this can SIGNIFICANTLY increase memory/CPU usage)
         */
        MemoryChain* GetAllocatedPointers();

        /**
         * @brief Provides amount of allocated bytes
         *
         * @return size_t (size_t of allocated bytes)
         *
         * @note This profiler works without "DEEP_MEMORY_PROFILING"
         */
        size_t GetAllocatedSize();

        /**
         * @brief automaticaly logs all unallocated blocks at this moment
         *
         * @return bool (true if allocated blocks been detected, false otherwise)
         *
         * @details If "DEEP_MEMORY_PROFILING" enabled, logs will be provided with all tagged blocks and amount of untagged blocks. If DMP disabled logger will store only amount of allocated bytes
         */
        bool LogLeaks();
    }
    
}




//Tagged pointers

/**
 * @brief "new" operator with memory allocation tracing and block tagging
 *
 * @param[in] size Expected block size (calculates automaticaly)
 * @param[in] label Display tag for block
 * @return void* (pointer to allocated block, or nullpt if allocation failed)
 *
 * @details Info from label will be displayed in memory profiler, and LeakLogger
 */
void* operator new(const size_t size, char const* const label);

/**
 * @brief "new" operator for arrays with memory allocation tracing and block tagging
 *
 * @param[in] size Expected block size (calculates automaticaly)
 * @param[in] label Display tag for block
 * @return void* (pointer to allocated block, or nullpt if allocation failed)
 *
 * @details Info from label will be displayed in memory profiler, and LeakLogger
 */
void* operator new [](const size_t size, char const* const label);

//Default pointers

/**
 * @brief "new" operator with memory allocation tracing
 *
 * @param[in] size Expected block size (calculates automaticaly)
 * @return void* (pointer to allocated block, or nullpt if allocation failed)
 *
 * @details All untagged memory blocks will be tagged as "Untagged"
 */
void* operator new(const std::size_t size);

/**
 * @brief "new" operator for arrays with memory allocation tracing
 *
 * @param[in] size Expected block size (calculates automaticaly)
 * @return void* (pointer to allocated block, or nullpt if allocation failed)
 *
 * @details All untagged memory blocks will be tagged as "Untagged"
 */
void* operator new[](const std::size_t size);
 
//Cleaners

/**
 * @brief delete operator with memory deallocation tracing
 *
 * @param[in] ptr Pointer for deallocation
 * @param[in] size size of deallocating block (calculates automaticaly)
 */
void operator delete(void* const ptr, const size_t size) noexcept;

/**
 * @brief delete operator for arrays with memory deallocation tracing
 *
 * @param[in] ptr Pointer for deallocation
 */
void operator delete[](void* const ptr) noexcept;




#endif
