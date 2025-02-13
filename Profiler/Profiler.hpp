#ifndef PROFILER_H
#define PROFILER_H

#include <chrono>
#include <string>
#include <vector>
#include "../SimpleLogger/SimpleLogger.hpp"
#include "../SmalFuncs/SmalFuncs.hpp"
#include "../ImGui/imgui/imgui.h"
#include "../ImGui/implot/implot.h"

#include "MemoryProfiler/MemoryProfiler.hpp"

//Buffer size for diagrams (in frames)
#define PLOT_TIMEPLINE_SIZE 600
//Target amount of frames per second
#define TARGET_FPS 75

namespace ACD{


    /**
     * @brief Internal class for detecting CPU time, emory usage and network packets
     *
     * @warning You shouldn't create profilers by your own
     *
     */
    class Profiler{
        public:

            /**
             * @brief Error codes for, @ref Profiler "Profiler" class
             *
             */
            enum class ProfilerRetCodes:int{
                /**
                 * @brief Success
                 *
                 */
                OK=0,
                /**
                 * @brief Attempt to acces profiler without proper setup
                 *
                 */
                PROFILER_NOT_READY=1,
                /**
                 * @brief Wrong subwindow ID
                 *
                 */
                NO_SUBWINDOW_ID=2
            };

        private:
            int logic_time;
            int input_time;
            int frame_time;
            int subwindow_total_time;
            int halt_time;

            int time_stamp;
            int additional_time_stamp;

            DataTimeline<float>* logic_timeline;
            DataTimeline<float>* input_timeline;
            DataTimeline<float>* frame_timeline;
            DataTimeline<float>* subwindows_timeline;
            DataTimeline<float>* halt_timeline;

            DataTimeline<float>* allocated_size;

            float plot_x_value[PLOT_TIMEPLINE_SIZE];
            const char** subwindows_names_char;

            float* subwindow_each_time;
            unsigned int subwindows_amount;

            int frametime_zoom_x;
            int frametime_zoom_y;

            int memory_zoom_x;
            int memory_zoom_y;

            float max_memory;

            bool is_ready;
            bool show_imgui_profiler;

        public:
            /**
             * @brief Default constructor
             *
             * @warning This class is not expected to be called manualy
             *
             */
            Profiler();
            /**
             * @brief Copy constructor
             *
             * @param[in] origin source of copying
             *
             * @warning This class supposed to be unic, so all ptr dot copy data, only pointers
             */
            Profiler(const Profiler& origin);

            /**
             * @brief Copy constructor
             *
             * @param[in] origin source of copying
             * @return ACD::Profiler& (Copied profiler)
             *
             * @warning This class supposed to be unic, so all ptr dot copy data, only pointers
             */
            Profiler& operator=(const Profiler& origin);
            /**
             * @brief Bound profiler timelines to all registered subwindows
             *
             * @param[in] new_amount amount of registered subwindows
             * @param[in] inp_sunbwindow_names Vector of subwindow names
             */
            void SetSubwindowsAmount(unsigned int new_amount, std::vector<const char*> inp_sunbwindow_names);
            /**
             * @brief Set timestamp for logic
             *
             * @return ACD::Profiler::ProfilerRetCodes @ref ProfilerRetCodes
             */
            ProfilerRetCodes StartLogic();
            /**
             * @brief Set timestamp for input
             *
             * @return ACD::Profiler::ProfilerRetCodes @ref ProfilerRetCodes
             */
            ProfilerRetCodes StartInput();
            /**
             * @brief Set timestamp for frame
             *
             * @return ACD::Profiler::ProfilerRetCodes @ref ProfilerRetCodes
             */
            ProfilerRetCodes StartFrame();
            /**
             * @brief Set timestamp for All subwindows
             *
             * @return ACD::Profiler::ProfilerRetCodes @ref ProfilerRetCodes
             */
            ProfilerRetCodes StartSubwindows();
            /**
             * @brief Set timestamp for each subwindow
             *
             * @param[in] id id of shown subwindow
             *
             * @return ACD::Profiler::ProfilerRetCodes @ref ProfilerRetCodes
             */
            ProfilerRetCodes EndSubwindow(int id);
            /**
             * @brief Set timestamp for halt
             *
             * @return ACD::Profiler::ProfilerRetCodes @ref ProfilerRetCodes
             */
            ProfilerRetCodes EndSubwindows();
            /**
             * @brief Draw profiler widget
             *
             * @param[in] p_open is show window
             */
            void Show(bool *p_open);
            /**
             * @brief Clear all profiler data
             *
             */
            void StopProfiler();
            ~Profiler();

    };
}

#endif
