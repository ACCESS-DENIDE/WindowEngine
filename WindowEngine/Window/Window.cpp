#include "Window.hpp"


void ACD::glfw_error_callback(int error, const char *description)
{   
    s_log.Log("GLFW Error ID: "+ std::to_string(error) + " Description: " + description, LoggingLevel::CRIT, "GLFW");
}

void ACD::Window::Setup(ImVec2 dim, std::string title, ImGuiConfigFlags flags, UIStyle ui_style)
{
    glfwSetErrorCallback(glfw_error_callback);
    if (!glfwInit()){
        s_log.Log("Failed to initialize GLFW", LoggingLevel::CRIT, "GLFW");
        return ;
    }
        
    window = glfwCreateWindow(dim.x, dim.y, title.c_str(), nullptr, nullptr);
    if (window == nullptr){
            s_log.Log("Failed to create GLFW window", LoggingLevel::CRIT, "GLFW");
        return ;
    }
    subwindows=nullptr;
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    io = &(ImGui::GetIO());
    (void)(*io);
    io->ConfigFlags = flags;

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
    is_setedup=true;
    subwindow_count=0;
    subwindows=nullptr;
    is_showing=false;
    is_minimized=false;
    is_process_minimized=false;

    input_server=InputServer(io);
}

bool ACD::Window::ProcessInput()
{
    glfwPollEvents();
    if (glfwGetWindowAttrib(window, GLFW_ICONIFIED) != 0)
    {
        ImGui_ImplGlfw_Sleep(10);
        return true;
    }
    else{
        input_server.PollInputs();
    }

    return false;
}

void ACD::Window::GenerateFrame()
{
    ImGui::Text("Looks like you forgot to override default display function!");       
}
void ACD::Window::Initiation()
{
    s_log.Log("Window default initiation is not overriden", LoggingLevel::WARN, "Window");
}
void ACD::Window::FrameLogic()
{
    s_log.Log("Window default logic function is not overriden", LoggingLevel::WARN, "Window");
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
            s_log.Log("Subwindow " + std::string(sub_window_name) + " rendered with problems", LoggingLevel::WARN, "Window");
            break;
        case SubWindowResult::CRIT:
            s_log.Log("Subwindow " + std::string(sub_window_name) + " rendered with critical problems", LoggingLevel::CRIT, "Window");
            is_showing=false; 
            break;
        default:
            s_log.Log("Dies of cringe (unaccessable code region accessed)", LoggingLevel::CRIT, "Window");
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

ACD::Window::Window()
{
    is_setedup=false;
    Setup(DEFAULT_DIMENSINOS, DEFAULT_TITLE, DEFAULT_FLAGS, DEFAULT_UI_STYLE);
}

ACD::Window::Window(ImVec2 dim, std::string title, ImGuiConfigFlags flags, UIStyle ui_style)
{
    is_setedup=false;
    Setup(dim, title, flags, ui_style);
}

ACD::Window::Window(const Window &origin)
{
    this->window=origin.window;
    this->io=origin.io;
    this->style=origin.style;
    this->clear_color=origin.clear_color;
    this->subwindow_count=origin.subwindow_count;
    this->is_setedup=origin.is_setedup;
    this->choosed_ui_style=origin.choosed_ui_style;
    this->is_showing=origin.is_showing;

    this->subwindows=new SubWindow[subwindow_count];
    for(int i=0; i<subwindow_count; i++){
        this->subwindows[i]=origin.subwindows[i];
    }
}

ACD::InputServer *ACD::Window::GetInputServer()
{
    return (&input_server);
}

int ACD::Window::Launch()
{
    if (!is_setedup){
        return -1;
    }

    if(is_showing){
        return -2;
    }

    Initiation();

    is_showing=true;
    do
    {
        is_showing=!glfwWindowShouldClose(window);

        is_minimized=ProcessInput();

        if(is_minimized && !is_process_minimized){
            continue;
        }

        ImGui_ImplOpenGL2_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        if (IS_SHOW_DEMOWINDOW){
            ImGui::ShowDemoWindow();
        }

        GenerateFrame();

        for(int i=0; i<subwindow_count; i++){
            if(subwindows[i].is_open==nullptr){
                GenerateSubwindows(subwindows[i].title.c_str(), subwindows[i].is_open, subwindows[i].flags, subwindows[i].ptr);
            }
            else{
                if((*subwindows[i].is_open)){
                    GenerateSubwindows(subwindows[i].title.c_str(), subwindows[i].is_open, subwindows[i].flags, subwindows[i].ptr);
                }
            }
            
        }

        if(is_showing){
            RenderFrame();
        }
        
        
    }while (is_showing);

    ImGui_ImplOpenGL2_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}

int ACD::Window::AddSubwindow(std::string title, bool* open_flag, ImGuiWindowFlags flags, SubWindowResult (*ptr)(InputServer *io, bool *open_flag))
{
    SubWindow* buffer=new SubWindow[subwindow_count+1];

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
    
    return 0;
}

ACD::Window::~Window()
{
    if(subwindows!=nullptr){
        delete [] subwindows;
    }
    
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
    this->is_setedup=origin.is_setedup;
    this->choosed_ui_style=origin.choosed_ui_style;
    this->is_showing=origin.is_showing;

    this->subwindows=new SubWindow[subwindow_count];
    for(int i=0; i<subwindow_count; i++){
        this->subwindows[i]=origin.subwindows[i];
    }

    return *this;
}
