#include "Window.hpp"

const char* ACD::Window::WindowDefaults::DEFAULT_TITLE="Window";
const ImVec2 ACD::Window::WindowDefaults::DEFAULT_DIMENSINOS=ImVec2(1280, 720);


void ACD::glfw_error_callback(int error, const char *description)
{   
    s_log.Log("GLFW Error ID: "+ std::to_string(error) + " Description: " + description, Logger::LoggingLevel::CRIT, "GLFW");
}

ACD::Window::WindowRetCodes ACD::Window::Setup(ImVec2 dim, const char *title, ImGuiConfigFlags flags, UIStyle ui_style, WindowManager manager)
{

    switch(manager){
        case (Window::WindowManager::ANY):
            glfwInitHint(GLFW_PLATFORM, GLFW_ANY_PLATFORM);
            break;
        case (Window::WindowManager::WIN_32):
            glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_WIN32);
            break;
        case (Window::WindowManager::WAYLAND):
            glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_WAYLAND);
            break;
        case (Window::WindowManager::X11):
            glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);
            break;
        case (Window::WindowManager::COCOA):
            glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_COCOA);
            break;
        case (Window::WindowManager::UNDEF):
            glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_NULL);
            break;
        default:
            glfwInitHint(GLFW_PLATFORM, GLFW_ANY_PLATFORM);
            break;
    }

    glfwSetErrorCallback(glfw_error_callback);
    if (!glfwInit()){
        s_log.Log("Failed to initialize GLFW", Logger::LoggingLevel::CRIT, "GLFW");
        return WindowRetCodes::GLFW_ERROR;
    }

    window = glfwCreateWindow(dim.x, dim.y, title, nullptr, nullptr);
    if (window == nullptr){
            s_log.Log("Failed to create GLFW window", Logger::LoggingLevel::CRIT, "GLFW");
        return WindowRetCodes::GLFW_ERROR;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImPlot::CreateContext();
    io = &(ImGui::GetIO());
    (void)(*io);
    io->ConfigFlags = flags;

    choosen_ui_style=ui_style;
    switch (ui_style)
    {
        case UIStyle::Dark:
            ImGui::StyleColorsDark();
            break;
        case UIStyle::Light:
            ImGui::StyleColorsLight();
            break;
        case UIStyle::Classic:
            ImGui::StyleColorsClassic();
            break;
        default:
            ImGui::StyleColorsDark();
            break;
    }
   
    style = &(ImGui::GetStyle());
    if (io->ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
    {
        style->WindowRounding = 0.0f;
        style->Colors[ImGuiCol_WindowBg].w = 1.0f;
    }

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL2_Init();

    clear_color = DEFAULT_BACKGROUND_COLOR;
    is_ready=true;
    subwindow_count=0;
    subwindows=nullptr;
    is_showing=false;
    is_minimized=false;
    is_process_minimized=true;

    input_server=InputServer(io);

    my_profiler=Profiler();
    is_show_profiler=false;

    registered_clabacks=nullptr;
    registered_clabacks_amount=0;

    send_warning=true;

    return WindowRetCodes::OK;
}

ACD::Window::Window(const Window &origin)
{
    this->window=origin.window;
    this->io=origin.io;
    this->style=origin.style;
    this->clear_color=origin.clear_color;
    this->subwindow_count=origin.subwindow_count;
    this->is_ready=origin.is_ready;
    this->choosen_ui_style=origin.choosen_ui_style;
    this->is_showing=origin.is_showing;

    this->is_minimized=origin.is_minimized;
    this->is_process_minimized=origin.is_process_minimized;
    this->input_server=InputServer(this->io);
    this->registered_clabacks_amount=origin.registered_clabacks_amount;
    this->my_profiler=Profiler();
    this->is_show_profiler=origin.is_show_profiler;
    this->send_warning=origin.send_warning;

    this->registered_clabacks=nullptr;
    this->subwindows=nullptr;

    this->subwindows=origin.subwindows;
    this->subwindow_count=origin.subwindow_count;

    this->registered_clabacks=origin.registered_clabacks;
    this->registered_clabacks_amount=origin.registered_clabacks_amount;

}

ACD::Window ACD::Window::operator=(const Window &origin)
{
    if(this == &origin){
       return *this;
    }
    this->window=origin.window;
    this->io=origin.io;
    this->style=origin.style;
    this->clear_color=origin.clear_color;
    this->subwindow_count=origin.subwindow_count;
    this->is_ready=origin.is_ready;
    this->choosen_ui_style=origin.choosen_ui_style;
    this->is_showing=origin.is_showing;

    this->is_minimized=origin.is_minimized;
    this->is_process_minimized=origin.is_process_minimized;
    this->input_server=InputServer(this->io);
    this->registered_clabacks_amount=origin.registered_clabacks_amount;
    this->my_profiler=Profiler();
    this->is_show_profiler=origin.is_show_profiler;
    this->send_warning=origin.send_warning;

    if(this->registered_clabacks!=nullptr){
        delete [] this->registered_clabacks;
        this->registered_clabacks=nullptr;
    }
    if(this->subwindows!=nullptr){
        delete [] this->subwindows;
        this->subwindows=nullptr;
    }


    this->registered_clabacks=origin.registered_clabacks;
    this->registered_clabacks_amount=origin.registered_clabacks_amount;

    return *this;
}


bool ACD::Window::ProcessInput()
{

    glfwPollEvents();
    if (glfwGetWindowAttrib(window, GLFW_ICONIFIED) != 0)
    {
        //ImGui_ImplGlfw_Sleep(10);
        return true;
    }
    else{
        int events_amount=0;
        int* events=nullptr;
        input_server.PollInputs(&events, &events_amount);

        for(int i=0; i<events_amount; i++){
            switch (registered_clabacks[events[i]].mode)
            {
                case InputCallbackType::INTERNAL:
                    registered_clabacks[events[i]].ptr_internal(this);
                    break;
                case InputCallbackType::EXTERNAL:
                    registered_clabacks[events[i]].ptr_external();
                    break;
                default:
                    break;
            }
        }

        delete[] events;
    }

    return false;
}

void ACD::Window::GenerateFrame()
{
    ImGui::Text("Looks like you forgot to override default display function!");       
}
void ACD::Window::Initiation()
{
    s_log.Log("Window default initiation is not overriden", Logger::LoggingLevel::WARN, "Window");
}
void ACD::Window::FrameLogic()
{
    if(send_warning){
        s_log.Log("Window default logic function is not overriden", Logger::LoggingLevel::WARN, "Window");
        send_warning=false;
    }
}
void ACD::Window::GenerateSubwindows(const char *sub_window_name, bool *subwindow_o_flag, ImGuiWindowFlags subwindow_flags, SubWindowResult (*func_ptr)(InputServer *, bool *))
{
    SubWindowResult res=SubWindowResult::OK;
    ImGui::Begin(sub_window_name, subwindow_o_flag, subwindow_flags);
    res=func_ptr(&input_server, subwindow_o_flag);
    ImGui::End();

    switch(res){
        case SubWindowResult::OK:
            break;
        case SubWindowResult::WARN:
            s_log.Log("Subwindow " + std::string(sub_window_name) + " rendered with problems", Logger::LoggingLevel::WARN, "Window");
            break;
        case SubWindowResult::CRIT:
            s_log.Log("Subwindow " + std::string(sub_window_name) + " rendered with critical problems", Logger::LoggingLevel::CRIT, "Window");
            is_showing=false; 
            break;
        default:
            s_log.Log("Dies of cringe (unaccessable code region accessed)", Logger::LoggingLevel::CRIT, "Window");
            is_showing=false;
            break;
    }
}
void ACD::Window::RenderFrame()
{
    ImGui::Render();
    int display_w, display_h;
    glfwGetFramebufferSize(window, &display_w, &display_h);
    glViewport(0, 0, display_w, display_h);
    glClearColor(clear_color.x * clear_color.w, clear_color.y * clear_color.w, clear_color.z * clear_color.w, clear_color.w);
    glClear(GL_COLOR_BUFFER_BIT);

    ImGui_ImplOpenGL2_RenderDrawData(ImGui::GetDrawData());
    

    if (io->ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
    {
        GLFWwindow* backup_current_context = glfwGetCurrentContext();
        ImGui::UpdatePlatformWindows();
        ImGui::RenderPlatformWindowsDefault();
        glfwMakeContextCurrent(backup_current_context);
    }

    glfwMakeContextCurrent(window);
    glfwSwapBuffers(window);
}

ACD::InputServer::InputEventResult ACD::Window::SwitchProfiler(void* owner)
{
    Window* owner_cnv=(Window*)owner;
    owner_cnv->is_show_profiler=!owner_cnv->is_show_profiler;

    return InputServer::InputEventResult::SUCCESS;

}


ACD::Window::Window()
{
    is_ready=false;
    Setup(Window::WindowDefaults::DEFAULT_DIMENSINOS, Window::WindowDefaults::DEFAULT_TITLE, Window::WindowDefaults::DEFAULT_FLAGS, Window::WindowDefaults::DEFAULT_UI_STYLE, Window::WindowDefaults::DEFAULT_WINDOW_MANAGER);
}

ACD::Window::Window(ImVec2 dim, const char* title, ImGuiConfigFlags flags, UIStyle ui_style, WindowManager manager)
{
    is_ready=false;
    Setup(dim, title, flags, ui_style, manager);
}

ACD::InputServer *ACD::Window::GetInputServer()
{
    return (&input_server);
}

ACD::Window::WindowRetCodes ACD::Window::Launch()
{
    if (!is_ready){
        return WindowRetCodes::NOT_READY;
    }

    if(is_showing){
        return WindowRetCodes::HIDDEN;
    }

    {
        std::vector<const char*> subwindow_names(subwindow_count);
        for(int i=0; i<subwindow_count; i++){
            subwindow_names[i]=subwindows[i].title;
        }
        my_profiler.SetSubwindowsAmount(subwindow_count, subwindow_names);
    }

    AddInputEvent("ToggleProfiler", ImGuiKey_F3, InputServer::Modifiers(), InputServer::InputType::PRESS, &SwitchProfiler);
    Initiation();

    input_server.Lock();

    is_showing=true;
    do
    {
        my_profiler.StartLogic();
        is_showing=!glfwWindowShouldClose(window);
        if(!is_showing){
            break;
        }

        FrameLogic();

        my_profiler.StartInput();
        is_minimized=ProcessInput();

        if(is_minimized && !is_process_minimized){
            continue;
        }

        my_profiler.StartFrame();
        ImGui_ImplOpenGL2_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        if (IS_SHOW_DEMOWINDOW){
            ImGui::ShowDemoWindow();
        }

        GenerateFrame();

        my_profiler.StartSubwindows();

        for(int i=0; i<subwindow_count; i++){
            if(subwindows[i].is_open==nullptr){
                GenerateSubwindows(subwindows[i].title, subwindows[i].is_open, subwindows[i].flags, subwindows[i].ptr);
            }
            else{
                if((*subwindows[i].is_open)){
                    GenerateSubwindows(subwindows[i].title, subwindows[i].is_open, subwindows[i].flags, subwindows[i].ptr);
                }
            }
            my_profiler.EndSubwindow(i);
            
        }

        my_profiler.EndSubwindows();

        if(is_show_profiler){
            my_profiler.Show(&is_show_profiler);
        }
        
        if(is_showing){
            RenderFrame();
        }
        
        
    }while (is_showing);

    ImGui_ImplOpenGL2_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImPlot::DestroyContext();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();

    my_profiler.StopProfiler();
    input_server.StopInputServer();
    if(subwindows!=nullptr){
        delete [] subwindows;
        subwindows=nullptr;
    }

    if(registered_clabacks!=nullptr){
        delete [] registered_clabacks;
        registered_clabacks=nullptr;
    }

    is_ready=false;

    return WindowRetCodes::OK;
}

ACD::Window::WindowRetCodes ACD::Window::AddSubwindow(const char* title, bool* open_flag, ImGuiWindowFlags flags, SubWindowResult (*ptr)(InputServer *io, bool *open_flag))
{

    SubWindow* buffer=new("Subwindow list") SubWindow[subwindow_count+1];

    for (int i = 0; i < subwindow_count; i++)
    {
        buffer[i]=subwindows[i];
    }

    buffer[subwindow_count].title=title;
    buffer[subwindow_count].flags=flags;
    buffer[subwindow_count].ptr=ptr;
    buffer[subwindow_count].is_open= open_flag;

    if(subwindows!=nullptr){
        for (int i = 0; i < subwindow_count; i++)
        {
            delete subwindows[i].is_open;
        }
        
        delete [] subwindows;
    }

    subwindows=buffer;
    subwindow_count++;
    
    return WindowRetCodes::OK;
}

ACD::InputServer::InputServerRetCodes ACD::Window::AddInputEvent(const char* event_name, ImGuiKey key, InputServer::Modifiers modifiers, InputServer::InputType type, InputServer::InputEventResult(*callback)(void* owner), const char* group_name)
{   
    InputServer::InputEvent event;
    InputCalback input_calback;
    event.display_name=event_name;
    event.key_id=key;
    event.modifiers=modifiers;
    event.type=type;
    event.id=registered_clabacks_amount;
    input_calback.ptr_internal=callback;
    input_calback.ptr_external=nullptr;
    input_calback.mode=InputCallbackType::INTERNAL;
    PtrProcessing::AppendArray(&registered_clabacks, input_calback, &registered_clabacks_amount, "Appended Callback");
    return input_server.AddEvent(event, group_name);
}


ACD::InputServer::InputServerRetCodes ACD::Window::AddInputEvent(const char *event_name, ImGuiKey key, InputServer::Modifiers modifiers, InputServer::InputType type, InputServer::InputEventResult (*callback)(), const char* group_name)
{
    InputServer::InputEvent event;
    InputCalback input_calback;
    event.display_name=event_name;
    event.key_id=key;
    event.modifiers=modifiers;
    event.type=type;
    event.id=registered_clabacks_amount;
    input_calback.ptr_internal=nullptr;
    input_calback.ptr_external=callback;
    input_calback.mode=InputCallbackType::EXTERNAL;
    PtrProcessing::AppendArray(&registered_clabacks, input_calback, &registered_clabacks_amount, "Appended Callback");
    return input_server.AddEvent(event, group_name);
}

ACD::InputServer::InputServerRetCodes ACD::Window::AddInputGroup(const char* group_name)
{
    return input_server.AddGroup(group_name);
}

ACD::Window::~Window()
{
    
}

