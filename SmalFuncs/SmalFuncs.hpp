#ifndef SMAL_FUNCS_H
#define SMAL_FUNCS_H

#include "../SimpleLogger/SimpleLogger.hpp"
#include "../Profiler/MemoryProfiler/MemoryProfiler.hpp"

#define DEFAULT_TIMELINE_SIZE 600



namespace ACD{

    /**
     * @brief Contains all functions for ease work with pointers
     *
     */
    namespace PtrProcessing{
        template<typename ptr_type>
        /**
         * @brief copy one pointer data to another
         *
         * @param[in] source source pointer
         * @param[in] source_size source size
         * @param[out] target pointer to target pointer
         * @param[out] target_size_var pointer to size variable of target
         * @param[in] tag displayname for Profiler
         *
         * @warning target MUST be nullptr before entering function
         */
        void CopyPtr(const ptr_type*const source, const unsigned int source_size, ptr_type** target, unsigned int* target_size_var, const char * tag){
            if((*target)!=nullptr){
                s_log.Log("Target is not nullptr, deleting target before copying.", Logger::LoggingLevel::CRIT, "ACD::CopyPtr");
                return;
            }
            (*target)=new(tag) ptr_type[source_size];
            (*target_size_var)=source_size;
            for(long i=0; i<source_size; i++){
                (*target)[i]=source[i];
            }

        }



        /**
         * @brief Copy Cstring to another pointer
         *
         * @param[in] source source string
         * @param[out] dest pointer to destination pointer
         * @param[in] tag displayname for profiler
         *
         * @warning target MUST be nullptr before entering function
         *
         */
        void Strcopy(const char* source, char** dest, const char* tag);

        /**
         * @brief Structure for Cstring comparing
         *
         */
        struct CompareStrings
        {
            /**
             * @brief CString comparer for std::map
             *
             * @param[in] a left CString
             * @param[in] b right CString
             * @return bool (true if left < right, false otherwise)
             */
            bool operator()(char const *a, char const *b) const;

            /**
             * @brief Full CString comparator
             *
             * @param[in] a left
             * @param[in] b right
             * @return int (-1 if left less then right, = if string equal, 1 if left greater than right)
             */
            static int FullCompare(char const *a, char const *b);
        };


        template<typename arr_type>
        /**
         * @brief Provides binary search for array
         *
         * @param[in] arr source array
         * @param[in] arr_size size of the array
         * @param[in] value Expected value
         * @return -1 if element not found, index otherwise
         */
        int BinarySearch(arr_type* const arr, const int arr_size, const arr_type value){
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

        template<typename arr_type>
        /**
         * @brief Append data to pointer array
         *
         * @param[out] arr Pointer to array
         * @param[in] value new value
         * @param[out] arr_size pointer to size variable of array
         * @param[in] tag Displayname for profiler
         */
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

    }




    template<typename data_type>
    /**
     * @brief Provides container with history of values
     *
     */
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
            /**
             * @brief Default constructor
             *
             */
            DataTimeline(){
                Setup(DEFAULT_TIMELINE_SIZE);
            };
            /**
             * @brief Constructor with custom history size
             *
             * @param initial_size size of history
             */
            DataTimeline(unsigned int initial_size){
                Setup(initial_size);
            };
            /**
             * @brief Copy constructor for data timeline
             *
             * @param origin source of data timeline
             *
             * @warning this constructor copy all data to new pointer
             */
            DataTimeline(const DataTimeline<data_type>& origin){
                data=nullptr;
                PtrProcessing::CopyPtr(origin.data, origin.data_size, &data, &data_size);
            }
            /**
             * @brief copy operator for timeline data
             *
             * @param origin source of data timeline
             * @return Copy of origin
             *
             * @warning this constructor copy all data to new pointer
             */
            DataTimeline& operator=(const DataTimeline<data_type>& origin){
                if(this == &origin){
                    return *this;
                }
                if(data!=nullptr){
                    delete[] data;
                }
                data=nullptr;
                PtrProcessing::CopyPtr(origin.data, origin.data_size, &data, &data_size, "copied timeline data");
                return *this;
            }
            /**
             * @brief Appends data to timeline
             *
             * @param new_data new value
             */
            void AddData(data_type new_data){
                for (int i = data_size-1; i > 0; i--)
                {
                    data[i]=data[i-1];
                }

                data[0]=new_data;
            };
            /**
             * @brief Returns pointer to begining of timeline
             *
             * @return Pointer to begining
             */
            data_type* GetData(){
                return data;
            };
            ~DataTimeline(){
                delete[] data;
            };
    };

}

#endif
