#include "MemoryProfiler.hpp"

static size_t allocated_size=0;
void ACD::Chain::UpdateLast(Chain *caller, Chain *new_last)
{
    if(caller==last){
        last=new_last;
    }
}
ACD::Chain::Chain()
{
    next=nullptr;
    prev=nullptr;
    last=this;

    pointer=nullptr;
    meta_data.tag=nullptr;
    meta_data.size=0;
    top=this;
    

    is_top=true;

}

const char tag_not_given[]="Tag_Not_provided";


void ACD::Chain::Add(void* ptr, char const* tag, size_t size, bool is_tagged, unsigned int new_id)
{
    last->pointer=ptr;
    last->meta_data.is_tagged=is_tagged;
    last->meta_data.tag=tag;
    last->meta_data.size=size;
    
    last->next=(Chain*)std::malloc(sizeof(ACD::Chain));
    allocated_size+=sizeof(ACD::Chain);
    last->next->prev=last;
    last->next->next=nullptr;
    last->next->top=this;
    last->next->pointer=nullptr;
    last->next->meta_data.tag=nullptr;
    last->next->meta_data.size=0;
    last->next->is_top=false;
    last=last->next;
}

void ACD::Chain::Remove(void *ptr, bool flag)
{
    if(pointer==nullptr){
        prev->Remove(ptr, false);
        return;
    }
    if(flag){
        last->Remove(ptr, false);
        return;
    }
    if(pointer==ptr){
        if(is_top){
            if(next!=nullptr){
                pointer=next->pointer;
                meta_data=next->meta_data;
                if(next->next!=nullptr){
                    next->next->prev=this;
                }
                else{
                    last=next->prev;
                }
                Chain* temp=next;
                next=next->next;
                
                free(temp);
                allocated_size-=sizeof(ACD::Chain);
            }else
            {
                pointer=nullptr;
                meta_data.tag=nullptr;
                meta_data.size=0;
                last=this;
            }
        }
        else
        {
            prev->next=next;
            if(next!=nullptr){
                next->prev=prev;
            }
            else{
                top->last=prev;
            }

            
            allocated_size-=sizeof(ACD::Chain);
            free(this);
        }
    }
    else
    {
        prev->Remove(ptr, false);
    }
}

size_t ACD::Chain::GetSize(void *ptr, bool flag)
{
    if(pointer==nullptr){
        
        return prev->GetSize(ptr, false);
    }
    if(flag){
        
        return last->GetSize(ptr, false);
    }
    if(pointer==ptr){
        return meta_data.size;
    }
    else
    {
        return prev->GetSize(ptr, false);
    }
}

void ACD::Chain::GetData(char const**name_holder, size_t *size_holder, void **ptr_holder)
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

ACD::Chain::~Chain()
{
}

ACD::Chain *ACD::Chain::GetNext()
{
    return next;
}

bool ACD::Chain::IsValid()
{
    return next!=nullptr;
}

static ACD::Chain ptr_chain;


ACD::Chain *ACD::GetAllocatedPointers()
{
    if(STORE_PTR_DATA){
        return &ptr_chain;
    }
    else
    {
        return nullptr;
    }
}

size_t ACD::GetAllocatedSize()
{
    return allocated_size;
}

bool ACD::LogLeaks()
{
    Chain* ptrs=GetAllocatedPointers();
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

        ACD::s_log.Log("Unallocated:" + std::string(tag), ACD::LoggingLevel::CRIT, "Heap");
        tagged_cou+=ptr_size;

    }

    if(untagged_cou==0 && tagged_cou==0){
        ACD::s_log.Log("No leaks detected", ACD::LoggingLevel::WARN, "Heap");
        return false;
    }

    ACD::s_log.Log("Total tagged objects: "+std::to_string(tagged_cou), ACD::LoggingLevel::CRIT, "Heap");
    ACD::s_log.Log("Total untagged objects: "+std::to_string(untagged_cou), ACD::LoggingLevel::CRIT, "Heap");

    return true;

}

#ifndef DISABLE_SPECIAL_ALLOCATORS

void* operator new(size_t size, char const* label)
{
    if(size==0){
        size++;
    }

    void* ptr=nullptr;
    if(!(ptr=std::malloc(size))){
        throw std::bad_alloc{};
    }

    allocated_size+=size;


    if(STORE_PTR_DATA){
        ptr_chain.Add(ptr, label, size, true);
    }
    
    return ptr;
};

void* operator new [](size_t size, char const* label)
{
    if(size==0){
        size++;
    }

    void* ptr=nullptr;
    if(!(ptr=std::malloc(size+sizeof(size_t)))){
        throw std::bad_alloc{};
    }

    allocated_size+=size+sizeof(size_t);

    size_t* ptr_size=(size_t*)ptr;
    ptr_size[0]=size;
    ptr=(void*)(ptr_size+1);

    if(STORE_PTR_DATA){
        ptr_chain.Add(ptr, label, size, true);
    }

    return ptr;
};


void *operator new(std::size_t size)
{
    if(size==0){
        size++;
    }

    void* ptr=nullptr;
    if(!(ptr=std::malloc(size))){
        throw std::bad_alloc{};
    }

    allocated_size+=size;


    if(STORE_PTR_DATA){
        ptr_chain.Add(ptr, tag_not_given, size, false);
    }
    
    return ptr;
}

void *operator new[](std::size_t size)
{
    if(size==0){
        size++;
    }

    void* ptr=nullptr;
    if(!(ptr=std::malloc(size+sizeof(size_t)))){
        throw std::bad_alloc{};
    }

    allocated_size+=size+sizeof(size_t);

    size_t* ptr_size=(size_t*)ptr;
    ptr_size[0]=size;
    ptr=(void*)(ptr_size+1);

    if(STORE_PTR_DATA){
        ptr_chain.Add(ptr, tag_not_given, size, false);
    }

    return ptr;
}



void operator delete(void *ptr, size_t size) noexcept
{
    if(STORE_PTR_DATA){  
        ptr_chain.Remove(ptr);
    }

    allocated_size-=size;
    

    std::free(ptr);
}


void operator delete[](void *ptr) noexcept
{

    if(STORE_PTR_DATA){  
        ptr_chain.Remove(ptr);
    }

    size_t* ptr_size=(size_t*)ptr;
    allocated_size-=ptr_size[-1]+sizeof(size_t);
    ptr=(void*)(ptr_size-1);

    std::free(ptr);
}

#endif