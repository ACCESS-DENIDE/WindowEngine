#include "Profiler.hpp"

ACD::Profiler::Profiler()
{
    logic_time=0;
    input_time=0;
    frame_time=0;
    subwindow_total_time=0;
    halt_time=0;
    additional_time_stamp=0;
    subwindows_amount=0;
    time_stamp=std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::system_clock::now().time_since_epoch()).count();

    is_ready=false;

    logic_timeline=ACD::DataTimeline<float>(PLOT_TIMEPLINE_SIZE);
    input_timeline=ACD::DataTimeline<float>(PLOT_TIMEPLINE_SIZE);
    frame_timeline=ACD::DataTimeline<float>(PLOT_TIMEPLINE_SIZE);
    subwindows_timeline=ACD::DataTimeline<float>(PLOT_TIMEPLINE_SIZE);
    halt_timeline=ACD::DataTimeline<float>(PLOT_TIMEPLINE_SIZE);

    allocated_size=ACD::DataTimeline<float>(PLOT_TIMEPLINE_SIZE);

    for (int i = 0; i < PLOT_TIMEPLINE_SIZE; i++)
    {
        plot_x_value[i]=0-i;
    }
    
    subwindow_each_time=nullptr;

    subwindows_names_char=nullptr;

    max_memory=float(ACD::GetAllocatedSize())/(1048576);

    frametime_zoom_x=100;
    frametime_zoom_y=100;

    memory_zoom_x=100;
    memory_zoom_y=100;

    show_imgui_profiler=false;

}

ACD::Profiler::Profiler(const Profiler &origin)
{
    this->logic_time=origin.logic_time;
    this->input_time=origin.input_time;
    this->frame_time=origin.frame_time;
    this->subwindow_total_time=origin.subwindow_total_time;
    this->halt_time=origin.halt_time;
    this->time_stamp=origin.time_stamp;

    this->logic_timeline=origin.logic_timeline;
    this->input_timeline=origin.input_timeline;
    this->frame_timeline=origin.frame_timeline;
    this->subwindows_timeline=origin.subwindows_timeline;
    this->halt_timeline=origin.halt_timeline;

    for (int i = 0; i < PLOT_TIMEPLINE_SIZE; i++)
    {
        plot_x_value[i]=0-i;
    }

    subwindows_names_char=nullptr;

    if(origin.subwindows_amount>0){
        subwindows_names_char=new("Subwindow name holder (Profiler)") const char*[origin.subwindows_amount];
        for(int i=0; i<origin.subwindows_amount; i++){
            subwindows_names_char[i]=origin.subwindows_names_char[i];
        }
    }

    ACD::CopyPtr(origin.subwindow_each_time, origin.subwindows_amount, &this->subwindow_each_time, &this->subwindows_amount, "Copied subwindow names (Profiler)");

    this->is_ready=origin.is_ready;
    
    frametime_zoom_x=origin.frametime_zoom_x;
    frametime_zoom_y=origin.frametime_zoom_y;

    
    this->show_imgui_profiler=origin.show_imgui_profiler;
}

ACD::Profiler &ACD::Profiler::operator=(const Profiler &origin)
{
    if(this==&origin){
        return *this;
    }

    this->logic_time=origin.logic_time;
    this->input_time=origin.input_time;
    this->frame_time=origin.frame_time;
    this->subwindow_total_time=origin.subwindow_total_time;
    this->halt_time=origin.halt_time;
    this->time_stamp=origin.time_stamp;

    this->logic_timeline=origin.logic_timeline;
    this->input_timeline=origin.input_timeline;
    this->frame_timeline=origin.frame_timeline;
    this->subwindows_timeline=origin.subwindows_timeline;
    this->halt_timeline=origin.halt_timeline;

    for (int i = 0; i < PLOT_TIMEPLINE_SIZE; i++)
    {
        plot_x_value[i]=0-i;
    }

    subwindows_names_char=nullptr;

    if(origin.subwindows_amount>0){
        subwindows_names_char=new("Subwindow name holder (Profiler)") const char*[origin.subwindows_amount];
        for(int i=0; i<origin.subwindows_amount; i++){
            subwindows_names_char[i]=origin.subwindows_names_char[i];
        }
    }

    if(this->subwindow_each_time!=nullptr){
        delete[] this->subwindow_each_time;
        this->subwindow_each_time=nullptr;
    }
    ACD::CopyPtr(origin.subwindow_each_time, origin.subwindows_amount, &this->subwindow_each_time, &this->subwindows_amount, "Copied subwindow names (profiler)");

    this->is_ready=origin.is_ready;


    frametime_zoom_x=origin.frametime_zoom_x;
    frametime_zoom_y=origin.frametime_zoom_y;

    this->show_imgui_profiler=origin.show_imgui_profiler;

    return *this;
}

void ACD::Profiler::SetSubwindowsAmount(unsigned int new_amount, std::vector<const char*> inp_subwindow_names)
{
    if(subwindow_each_time!=nullptr){
        delete[] subwindow_each_time;
    }

    subwindow_each_time=new("Subwindow frame times") float[new_amount];
    subwindows_amount=new_amount;

    for (int i = 0; i < subwindows_amount; i++)
    {
        subwindow_each_time[i]=0;
    }

    is_ready=true;
    
    subwindows_names_char=new("Subwindow names (Profiler)") const char*[subwindows_amount];

    for (int i = 0; i < subwindows_amount; i++)
    {
        subwindows_names_char[i]=inp_subwindow_names[i];
    }

}

int ACD::Profiler::StartLogic()
{
    if(!is_ready){
        ACD::s_log.Log("Profiler is not ready", LoggingLevel::ERR, "Profiler");
        return int(ProfilerRetCodes::PROFILER_NOT_READY);
    }

    int entry_stamp=std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::system_clock::now().time_since_epoch()).count();

    halt_time=entry_stamp-time_stamp;
    time_stamp=entry_stamp;

    return int(ProfilerRetCodes::SUCCESS);
}

int ACD::Profiler::StartInput()
{
    if(!is_ready){
        ACD::s_log.Log("Profiler is not ready", LoggingLevel::ERR, "Profiler");
        return int(ProfilerRetCodes::PROFILER_NOT_READY);
    }

    int entry_stamp=std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::system_clock::now().time_since_epoch()).count();

    logic_time=entry_stamp-time_stamp;
    time_stamp=entry_stamp;

    return int(ProfilerRetCodes::SUCCESS);
}

int ACD::Profiler::StartFrame()
{
    if(!is_ready){
        ACD::s_log.Log("Profiler is not ready", LoggingLevel::ERR, "Profiler");
        return int(ProfilerRetCodes::PROFILER_NOT_READY);
    }

    int entry_stamp=std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::system_clock::now().time_since_epoch()).count();

    input_time=entry_stamp-time_stamp;
    time_stamp=entry_stamp;

    return int(ProfilerRetCodes::SUCCESS);
}

int ACD::Profiler::StartSubwindows()
{
    if(!is_ready){
        ACD::s_log.Log("Profiler is not ready", LoggingLevel::ERR, "Profiler");
        return int(ProfilerRetCodes::PROFILER_NOT_READY);
    }

    int entry_stamp=std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::system_clock::now().time_since_epoch()).count();

    frame_time=entry_stamp-time_stamp;
    time_stamp=entry_stamp;
    additional_time_stamp=entry_stamp;
    
    return int(ProfilerRetCodes::SUCCESS);

}

int ACD::Profiler::EndSubwindow(int id)
{
    if(!is_ready){
        ACD::s_log.Log("Profiler is not ready", LoggingLevel::ERR, "Profiler");
        return int(ProfilerRetCodes::PROFILER_NOT_READY);
    }
    if(id>=subwindows_amount){
        ACD::s_log.Log("Unknown subwindow id", LoggingLevel::ERR, "Profiler");
        return int(ProfilerRetCodes::PROFILER_NOT_READY);
    }

    int entry_stamp=std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::system_clock::now().time_since_epoch()).count();

    subwindow_each_time[id]=(float)(entry_stamp-time_stamp)/1000.0f;
    time_stamp=entry_stamp;

    return int(ProfilerRetCodes::SUCCESS);
}

int ACD::Profiler::EndSubwindows()
{
    if(!is_ready){
        ACD::s_log.Log("Profiler is not ready", LoggingLevel::ERR, "Profiler");
        return int(ProfilerRetCodes::PROFILER_NOT_READY);
    }

    int entry_stamp=std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::system_clock::now().time_since_epoch()).count();

    if(subwindows_amount>0){
        subwindow_each_time[subwindows_amount-1]=(float)(entry_stamp-time_stamp)/1000.0f;
    }
    time_stamp=entry_stamp;

    subwindow_total_time=entry_stamp-additional_time_stamp;
    
    return int(ProfilerRetCodes::SUCCESS);
}

void ACD::Profiler::Show(bool *p_open)
{
    int total_time=logic_time+input_time+frame_time+subwindow_total_time+halt_time;
        
    float fixed_logic_time=(float)logic_time/1000.0f;
    float fixed_input_time=(float)input_time/1000.0f;
    float fixed_frame_time=(float)frame_time/1000.0f;
    float fixed_subwindow_time=(float)subwindow_total_time/1000.0f;
    float fixed_halt_time=(float)halt_time/1000.0f;
    float fixed_total_time=float(total_time)/1000.0f;

    logic_timeline.AddData(fixed_logic_time);
    input_timeline.AddData(fixed_input_time);
    frame_timeline.AddData(fixed_frame_time);
    subwindows_timeline.AddData(fixed_subwindow_time);
    halt_timeline.AddData(fixed_halt_time);
    allocated_size.AddData(float(GetAllocatedSize())/(1048576));

    ImGui::Begin("Profiler", p_open);
    if (ImGui::CollapsingHeader("Time"))
    {
        
        

        if(ImPlot::BeginPlot("##Time")){
            ImPlot::SetupAxes("T-frames", "Frametime", 0, 0);
            ImPlot::SetupAxisLimits(ImAxis_X1, -((frametime_zoom_x/100.0)*PLOT_TIMEPLINE_SIZE)+1, 0, ImGuiCond_Always);
            ImPlot::SetupAxisLimits(ImAxis_Y1, 0, (frametime_zoom_y/100.0)*((1000.0f / TARGET_FPS)*2), ImGuiCond_Always);
            ImPlot::PlotLine("Logic", plot_x_value, logic_timeline.GetData(), ((frametime_zoom_x/100.0)*PLOT_TIMEPLINE_SIZE));
            ImPlot::PlotLine("Input", plot_x_value, input_timeline.GetData(), ((frametime_zoom_x/100.0)*PLOT_TIMEPLINE_SIZE));
            ImPlot::PlotLine("Frame", plot_x_value, frame_timeline.GetData(), ((frametime_zoom_x/100.0)*PLOT_TIMEPLINE_SIZE));
            ImPlot::PlotLine("Subwindows", plot_x_value, subwindows_timeline.GetData(), ((frametime_zoom_x/100.0)*PLOT_TIMEPLINE_SIZE));
            ImPlot::PlotLine("Halt", plot_x_value, halt_timeline.GetData(), ((frametime_zoom_x/100.0)*PLOT_TIMEPLINE_SIZE));
            ImPlot::EndPlot();
        }
        ImGui::SliderInt("Frametime Zoom X", &frametime_zoom_x, 1, 100);
        ImGui::SliderInt("Frametime Zoom Y", &frametime_zoom_y, 1, 100);
        

        ImGui::Text("Logic: %f ms", fixed_logic_time);
        ImGui::Text("Input: %f ms", fixed_input_time);
        ImGui::Text("Frame: %f ms", fixed_frame_time);
        ImGui::Text("Subwindows: %f ms", fixed_subwindow_time);
        ImGui::Text("Halt: %f ms", fixed_halt_time);
        ImGui::Text("Total: %f ms", fixed_total_time);
        if(ImGui::TreeNode("Subwindows")){

            if(ImPlot::BeginPlot("##Subwindows Frametime")){
                ImPlot::SetupAxes(nullptr, nullptr, 0, 0);
                ImPlot::SetupAxisLimits(ImAxis_X1, 0, 1, ImGuiCond_Always);
                ImPlot::SetupAxisLimits(ImAxis_Y1, 0, 1, ImGuiCond_Always);
                ImPlot::PlotPieChart(subwindows_names_char, subwindow_each_time, subwindows_amount, 0.5, 0.5, 0.5, "%.1f", 90, ImPlotPieChartFlags_Normalize);
                ImPlot::EndPlot();
            }
            

            for (int i = 0; i < subwindows_amount; i++)
            {
                ImGui::Text("Subwindow %s: %f ms", subwindows_names_char[i], subwindow_each_time[i]);
            }

            ImGui::TreePop();
            
        }
        if((float)(total_time-halt_time)/1000.0f>(1000.0f / TARGET_FPS)){
            s_log.Log("Frame took too long. Logic: " +std::to_string(fixed_logic_time)+ " ms, Input: " +std::to_string(fixed_input_time)+ " ms, Frame: " +std::to_string(fixed_frame_time)+ " ms, Subwindows: " +std::to_string(fixed_subwindow_time), LoggingLevel::WARN, "Profiler");
        }

    }

    if (ImGui::CollapsingHeader("Memory"))
    {


        if(max_memory<float(GetAllocatedSize())/(1048576)){
            max_memory=float(GetAllocatedSize())/(1048576);
        }

        if(ImPlot::BeginPlot("##Memory usage")){
            ImPlot::SetupAxes("Time", "Allocated memory", 0, 0);
            ImPlot::SetupAxisLimits(ImAxis_X1, 0, -((memory_zoom_x/100.0)*PLOT_TIMEPLINE_SIZE)+1, ImGuiCond_Always);
            ImPlot::SetupAxisLimits(ImAxis_Y1, 0, ((memory_zoom_y/100.0)*(max_memory*1.5)), ImGuiCond_Always);
            ImPlot::PlotLine("Allocated memory", plot_x_value, allocated_size.GetData(), ((memory_zoom_x/100.0)*PLOT_TIMEPLINE_SIZE));
            ImPlot::EndPlot();
        }

        ImGui::SliderInt("Memory Zoom X", &memory_zoom_x, 1, 100);
        ImGui::SliderInt("Memory Zoom Y", &memory_zoom_y, 1, 100);
        ImGui::Text("Allocated memory: %.2f MB", float(GetAllocatedSize())/(1048576));
        ImGui::Text("Max allocated memory: %.2f. MB", max_memory);

        if(ImGui::TreeNode("Allocated pointers")){
            static bool hide_untagged;
            ImGui::Checkbox("Hide untagged", &hide_untagged);
            ACD::Chain* pointers=ACD::GetAllocatedPointers();
            const char* tag=nullptr;
            size_t ptr_size=0;
            void* ptr=nullptr;

            ImGui::BeginChild("ChildR", ImVec2(0, 260), ImGuiChildFlags_Borders);
            if (ImGui::BeginTable("Pointers", 1, ImGuiTableFlags_Resizable | ImGuiTableFlags_NoSavedSettings))
            {

                while(pointers->IsValid()){

                    pointers->GetData(&tag, &ptr_size, &ptr);
                    pointers=pointers->GetNext();
                    if(std::strcmp("Tag_Not_provided", tag)==0 && hide_untagged){
                        continue;
                    }
                    ImGui::TableNextColumn();
                    ImGui::Text("%s - %lu (%p)", tag, ptr_size, ptr);

                }
                ImGui::EndTable();
            }
            ImGui::EndChild();
            
            ImGui::TreePop();
        }

    }



    if(ImGui::Button("Show ImGui Profiler")){
        show_imgui_profiler=!show_imgui_profiler;
    }

    if(show_imgui_profiler){
        ImGui::ShowMetricsWindow(&show_imgui_profiler);
    }

    ImGui::End();
}

ACD::Profiler::~Profiler()
{
    if(subwindow_each_time!=nullptr){

        delete[] subwindow_each_time;
    }

    if(subwindows_names_char!=nullptr){
        
        delete[] subwindows_names_char;
        
    }
    

}
