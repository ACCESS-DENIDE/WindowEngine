#include "SmalFuncs.hpp"

void ACD::Strcopy(const char *source, char **dest, const char * tag)
{
    if((*dest)!=nullptr){
        s_log.Log("Target is not nullptr, deleting target before copying.", LoggingLevel::CRIT, "ACD::CopyPtr");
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

bool ACD::cmp_str::operator()(char const *a, char const *b) const
{
    
    return std::strcmp(a, b) < 0;

}
