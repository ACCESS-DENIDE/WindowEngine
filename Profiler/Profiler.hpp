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

    enum class ProfilerRetCodes:int{
        SUCCESS=0,
        PROFILER_NOT_READY=1,
        NO_SUBWINDOW_ID=2
    };

    class Profiler{
        private:
            int logic_time;
            int input_time;
            int frame_time;
            int subwindow_total_time;
            int halt_time;

            int time_stamp;
            int additional_time_stamp;

            DataTimeline<float> logic_timeline;
            DataTimeline<float> input_timeline;
            DataTimeline<float> frame_timeline;
            DataTimeline<float> subwindows_timeline;
            DataTimeline<float> halt_timeline;

            DataTimeline<float> allocated_size;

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
            Profiler();
            Profiler(const Profiler& origin);
            Profiler& operator=(const Profiler& origin);
            void SetSubwindowsAmount(unsigned int new_amount, std::vector<const char*> inp_sunbwindow_names);
            int StartLogic();
            int StartInput();
            int StartFrame();
            int StartSubwindows();
            int EndSubwindow(int id);
            int EndSubwindows();
            void Show(bool *p_open);
            ~Profiler();

    };
}

#endif