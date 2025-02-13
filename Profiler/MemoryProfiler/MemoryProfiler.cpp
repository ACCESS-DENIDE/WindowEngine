#include "MemoryProfiler.hpp"

static size_t allocated_size=0;

ACD::MemoryProfiler::MemoryChain::MemoryChain()
{
    is_top=true;

    last=this;
    next=nullptr;
    prev=nullptr;
    top=this;

    meta_data.is_tagged=false;
    meta_data.size=0;
    meta_data.tag=nullptr;
    pointer=nullptr;

}

const char tag_not_given[]="Tag_Not_provided";


void ACD::MemoryProfiler::MemoryChain::Add(void* const ptr, char const* const tag, size_t size, const bool is_tagged)
{
    last->pointer=ptr;
    last->meta_data.is_tagged=is_tagged;
    last->meta_data.size=size;
    last->meta_data.tag=tag;

    MemoryChain* new_elem=(MemoryChain*)std::malloc(sizeof(MemoryChain));
    new_elem->last=nullptr;
    new_elem->next=nullptr;
    new_elem->prev=last;
    new_elem->top=this;

    new_elem->is_top=false;

    last->next=new_elem;
    last=new_elem;
}

void ACD::MemoryProfiler::MemoryChain::Remove(void *const ptr, const bool flag)
{
    if(flag){
        last->prev->Remove(ptr, false);
        return;
    }

    if(ptr==pointer){
        if(is_top){
            if(next==nullptr){
                meta_data.is_tagged=false;
                meta_data.size=0;
                meta_data.tag=nullptr;
                pointer=nullptr;

                last=this;


            }
            else{
                meta_data.is_tagged=next->meta_data.is_tagged;
                meta_data.size=next->meta_data.size;
                meta_data.tag=next->meta_data.tag;
                pointer=next->pointer;
                if(next->next!=nullptr){
                    next->next->prev=this;
                }
                MemoryChain* tmp= next->next;
                free(next);
                next=tmp;

            }

        }
        else{
            if(next==nullptr){
                top->last=prev;
            }
            else{
                next->prev=prev;
            }

            prev->next=next;

            free(this);


        }
    }
    else{
        if(is_top){
            ACD::s_log.Log("Attempt to pasthrough top chain element.", ACD::Logger::LoggingLevel::CRIT, "Heap");
            //! MAYBE NOT A GOOD IDEA
            return;

        }
        prev->Remove(ptr, false);

    }

    if(top->last!=top && top->next==nullptr){
        s_log.Log("We fucked");
        return;
    }


}



void ACD::MemoryProfiler::MemoryChain::GetData(const char ** const name_holder, size_t * const size_holder, void ** const ptr_holder) const
{
    if(name_holder!=nullptr)
    {
        if(meta_data.tag==nullptr){
            (*name_holder)=tag_not_given;
        }
        else
        {
            (*name_holder)=meta_data.tag;
        };
    }

    if(size_holder!=nullptr)
    {
        (*size_holder)=meta_data.size;
    }
    
    if(ptr_holder!=nullptr){
        (*ptr_holder)=pointer;
    }
}

ACD::MemoryProfiler::MemoryChain::~MemoryChain()
{

}

ACD::MemoryProfiler::MemoryChain *ACD::MemoryProfiler::MemoryChain::GetNext() const
{
    return next;
}

bool ACD::MemoryProfiler::MemoryChain::IsValid() const
{
    return next!=nullptr;
}

static ACD::MemoryProfiler::MemoryChain ptr_chain;


ACD::MemoryProfiler::MemoryChain * ACD::MemoryProfiler::GetAllocatedPointers()
{
    if(STORE_PTR_DATA){
        return &ptr_chain;
    }
    else
    {
        return nullptr;
    }
}

size_t ACD::MemoryProfiler::GetAllocatedSize()
{
    return allocated_size;
}

bool ACD::MemoryProfiler::LogLeaks()
{
    if(allocated_size==0){
        ACD::s_log.Log("Memory leaks not detected.", ACD::Logger::LoggingLevel::WARN, "Heap");
        return false;
    }

    ACD::s_log.Log("Total unallocated size: "+std::to_string(allocated_size)+".", ACD::Logger::LoggingLevel::WARN, "Heap");

    if(STORE_PTR_DATA){

        MemoryChain* ptrs=GetAllocatedPointers();
        size_t untagged_cou=0;
        size_t tagged_cou=0;

        const char* tag=nullptr;
        size_t ptr_size=0;
        void* ptr=nullptr;
        while(ptrs->IsValid()){

            ptrs->GetData(&tag, &ptr_size, &ptr);
            ptrs=ptrs->GetNext();
            if(std::strcmp(tag_not_given, tag)==0){
                untagged_cou+=ptr_size;
                continue;
            }

            ACD::s_log.Log("Unallocated:" + std::string(tag), ACD::Logger::LoggingLevel::CRIT, "Heap");
            tagged_cou+=ptr_size;

        }

        if(untagged_cou==0 && tagged_cou==0){
            ACD::s_log.Log("No profilable leaks detected", ACD::Logger::LoggingLevel::WARN, "Heap");
            return true;
        }

        ACD::s_log.Log("Total tagged objects: "+std::to_string(tagged_cou), ACD::Logger::LoggingLevel::CRIT, "Heap");
        ACD::s_log.Log("Total untagged objects: "+std::to_string(untagged_cou), ACD::Logger::LoggingLevel::CRIT, "Heap");
    }
    else
    {
        ACD::s_log.Log("Deep memory profiling disabled, no further information.", ACD::Logger::LoggingLevel::WARN, "Heap");
    }

    return true;

}

#ifndef DISABLE_SPECIAL_ALLOCATORS

void* operator new(const size_t size, char const* const label)
{
    size_t expected_size=size;
    if(size==0){
        expected_size=1;
    }

    void* ptr=nullptr;
    if(!(ptr=std::malloc(expected_size))){
        throw std::bad_alloc{};
    }

    allocated_size+=expected_size;


    if(STORE_PTR_DATA){
        ptr_chain.Add(ptr, label, expected_size, true);
    }
    
    return ptr;
};

void* operator new [](const size_t size, char const* const label)
{
    size_t expected_size=size;
    if(size==0){
        expected_size=1;
    }

    void* ptr=nullptr;
    if(!(ptr=std::malloc(expected_size+sizeof(size_t)))){
        throw std::bad_alloc{};
    }

    allocated_size+=expected_size+sizeof(size_t);

    size_t* ptr_size=(size_t*)ptr;
    ptr_size[0]=expected_size;
    ptr=(void*)(ptr_size+1);

    if(STORE_PTR_DATA){
        ptr_chain.Add(ptr, label, expected_size, true);
    }

    return ptr;
};


void *operator new(const std::size_t size)
{
    size_t expected_size=size;
    if(size==0){
        expected_size=1;
    }

    void* ptr=nullptr;
    if(!(ptr=std::malloc(expected_size))){
        throw std::bad_alloc{};
    }

    allocated_size+=expected_size;


    if(STORE_PTR_DATA){
        ptr_chain.Add(ptr, tag_not_given, expected_size, false);
    }
    
    return ptr;
}

void *operator new[](const std::size_t size)
{
    size_t expected_size=size;
    if(size==0){
        expected_size=1;
    }

    void* ptr=nullptr;
    if(!(ptr=std::malloc(expected_size+sizeof(size_t)))){
        throw std::bad_alloc{};
    }

    allocated_size+=expected_size+sizeof(size_t);

    size_t* ptr_size=(size_t*)ptr;
    ptr_size[0]=expected_size;
    ptr=(void*)(ptr_size+1);

    if(STORE_PTR_DATA){
        ptr_chain.Add(ptr, tag_not_given, expected_size, false);
    }

    return ptr;
}



void operator delete(void * const ptr, const size_t size) noexcept
{
    if(STORE_PTR_DATA){  
        ptr_chain.Remove(ptr);
    }

    allocated_size-=size;
    

    std::free(ptr);
}


void operator delete[](void *const ptr) noexcept
{

    if(STORE_PTR_DATA){  
        ptr_chain.Remove(ptr);
    }

    size_t* ptr_size=(size_t*)ptr;
    allocated_size-=ptr_size[-1]+sizeof(size_t);
    void* shifted_ptr=(void*)(ptr_size-1);

    std::free(shifted_ptr);
}

#else

void* operator new(const size_t size, char const* const label)
{
    size_t expected_size=size;
    if(size==0){
        expected_size=1;
    }
    void* ptr=std::malloc(expected_size);

    return ptr;
};

void* operator new [](const size_t size, char const* const label)
{
    size_t expected_size=size;
    if(size==0){
        expected_size=1;
    }
    void* ptr=std::malloc(expected_size);

    return ptr;
};


void *operator new(const std::size_t size)
{
    size_t expected_size=size;
    if(size==0){
        expected_size=1;
    }
    void* ptr=std::malloc(expected_size);

    return ptr;
}

void *operator new[](const std::size_t size)
{
    size_t expected_size=size;
    if(size==0){
        expected_size=1;
    }
    void* ptr=std::malloc(expected_size);

    return ptr;
}



void operator delete(void *const ptr, const size_t size) noexcept
{

    std::free(ptr);
}


void operator delete[](void * const ptr) noexcept
{

    std::free(ptr);
}

#endif
