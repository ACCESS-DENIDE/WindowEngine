#ifndef PROFILER_H
#define PROFILER_H

namespace ACD{
    class Profiler{
        private:
            unsigned long long logic_time;
            unsigned long long input_time;
            unsigned long long frame_time;
            unsigned long long subwindow_total_time;
            unsigned long long halt_time;

            unsigned long long* subwindow_each_time;

            bool is_ready;

            void ProfilerFrame();
        public:
            Profiler();
            Profiler(const Profiler& origin);
            Profiler& operator=(const Profiler& origin);
            void StartLogic();
            void StartInput();
            void StartFrame();
            void StartSubwindows();
            void StartSubwindow(int id);
            void Show();
            ~Profiler();

    }
}

#endif