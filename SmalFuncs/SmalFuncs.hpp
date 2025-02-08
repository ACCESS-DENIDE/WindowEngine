#ifndef SMAL_FUNCS_H
#define SMAL_FUNCS_H

#include <cstring>

#include "../SimpleLogger/SimpleLogger.hpp"
#include "../Profiler/MemoryProfiler/MemoryProfiler.hpp"

#define DEFAULT_TIMELINE_SIZE 600



namespace ACD{

    template<typename ptr_type>
    void CopyPtr(const ptr_type*const source, const unsigned int source_size, ptr_type** target, unsigned int* target_size_var, const char * tag){
        if((*target)!=nullptr){
            s_log.Log("Target is not nullptr, deleting target before copying.", LoggingLevel::CRIT, "ACD::CopyPtr");
            return;
        }
        (*target)=new(tag) ptr_type[source_size];
        (*target_size_var)=source_size;
        for(long i=0; i<source_size; i++){
            (*target)[i]=source[i];
        }

    }

    template<typename arr_type>
    int BinarySearch(arr_type* arr, int arr_size, arr_type value){
        int left_size=arr_size/2;
        int right_size=arr_size-left_size;

        if(arr_size==0){
            return -1;
        }

        if(left_size==0 || right_size==0){
            if(arr[0]==value){
                return 0;
            }
            else{
                return -1;
            }
        }

        arr_type *left=new("Binary search left") arr_type[left_size];
        arr_type *right=new("Binary search right") arr_type[right_size];

        for(int i=0; i<left_size; i++){
            left[i]=arr[i];
        }

        for(int i=0; i<right_size; i++){
            right[i]=arr[i+left_size];
        }

        if(left[left_size-1]==value){
            delete[] left;
            delete[] right;
            return left_size-1;
        }
        if(right[0]==value){
            delete[] left;
            delete[] right;
            return left_size;
        }

        if(left[left_size-1]<value && right[0]>value){
            delete[] left;
            delete[] right;
            return -1;
        }

        if(left[left_size-1]>value){
            int ret= BinarySearch(left, left_size, value);

            delete [] left;
            delete [] right;

            return ret;            

        }

        if(right[0]<value){
            int ret=left_size+BinarySearch(right, right_size, value);

            delete [] left;
            delete [] right;

            if(ret!=-1){
                return ret+left_size;
            }
            return -1;
        }
        return -1;
    }

    template<typename data_type>
    class DataTimeline{
        private:

            data_type* data;
            unsigned int data_size;
            void Setup(unsigned int initial_size){
                data=new("Timeline data") data_type[initial_size];
                data_size=initial_size;
                for(int i=0; i<data_size; i++){
                    data[i]=0;
                }
            };
        public:
            DataTimeline(){
                Setup(DEFAULT_TIMELINE_SIZE);
            };
            DataTimeline(unsigned int initial_size){
                Setup(initial_size);
            };
            DataTimeline(const DataTimeline<data_type>& origin){
                data=nullptr;
                CopyPtr(origin.data, origin.data_size, &data, &data_size);
            }
            DataTimeline& operator=(const DataTimeline<data_type>& origin){
                if(this == &origin){
                    return *this;
                }
                if(data!=nullptr){
                    delete[] data;
                }
                data=nullptr;
                CopyPtr(origin.data, origin.data_size, &data, &data_size, "copied timeline data");
                return *this;
            }
            void AddData(data_type new_data){
                for (int i = data_size-1; i > 0; i--)
                {
                    data[i]=data[i-1];
                }

                data[0]=new_data;
            };
            data_type* GetData(){
                return data;
            };
            ~DataTimeline(){
                delete[] data;
            };
    };

    void Strcopy(const char* source, char** dest, const char* tag);

    template<typename arr_type>
    void AppendArray(arr_type** arr, arr_type value, unsigned int *arr_size, const char * tag){

        arr_type* temp=new(tag) arr_type[*arr_size+1];
        for(int i=0; i<*arr_size; i++){
            temp[i]=arr[0][i];
        }
        temp[*arr_size]=value;
        if((*arr)!=nullptr){
            delete[] (*arr);
            
        }
        (*arr)=temp;
        *arr_size=*arr_size+1;
    }


    struct cmp_str
    {
        bool operator()(char const *a, char const *b) const;
    };

}

#endif