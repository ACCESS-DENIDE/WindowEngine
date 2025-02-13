#include "SmalFuncs.hpp"

void ACD::PtrProcessing::Strcopy(const char *source, char **dest, const char * tag)
{
    if((*dest)!=nullptr){
        s_log.Log("Target is not nullptr, deleting target before copying.", Logger::LoggingLevel::CRIT, "ACD::CopyPtr");
        return;
    }

    if(source==nullptr){
        return;
    }
    
    int cou=-1;
    do{
        cou++;
    }while(source[cou]!='\0');
    cou++;
    (*dest)=new(tag) char[cou];
    for(int i=0; i<=cou; i++){
        dest[0][i]=source[i];
    }
}

bool ACD::PtrProcessing::CompareStrings::operator()(const char* a, const char* b) const
{
    return FullCompare(a, b) < 0;
}

int ACD::PtrProcessing::CompareStrings::FullCompare(const char* a, const char* b)
{
    unsigned int cou=0;
    while(a[cou] == b[cou]){
        if(a[cou]=='\0'){
            return 0;
        }
        cou++;
    }

    if(a[cou]>b[cou]){
        return 1;
    }
    else{
        return -1;
    }

    return 0;
}

