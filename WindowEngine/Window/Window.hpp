#ifndef WINDOW_CLASS
#define WINDOW_CLASS


#include "../../ImGui/imgui/imgui.h"
#include "../../ImGui/backend/imgui_impl_glfw.h"
#include "../../ImGui/backend/imgui_impl_opengl2.h"
#include "../../ImGui/GLFW/glfw3.h"

#include "../InputServer/InputServer.hpp"

#define IS_SHOW_DEMOWINDOW true
#define DEFAULT_BACKGROUND_COLOR ImVec4(0.45f, 0.55f, 0.60f, 1.00f)

#define DEFAULT_DIMENSINOS ImVec2(1280, 720)
#define DEFAULT_TITLE "Window"
#define DEFAULT_FLAGS ImGuiConfigFlags_NavEnableKeyboard|ImGuiConfigFlags_NavEnableGamepad|ImGuiConfigFlags_DockingEnable|ImGuiConfigFlags_ViewportsEnable
#define DEFAULT_UI_STYLE ACD::UIStyle::Dark


namespace ACD{

    enum class UIStyle{
        Dark=0,
        Classic=1,
        Light=2
    };
    enum class SubWindowResult{
        OK=0,
        WARN=1,
        CRIT=2
    };
    struct SubWindow{
        std::string title;
        bool* is_open;
        ImGuiWindowFlags flags;
        SubWindowResult (*ptr)(InputServer* io, bool *open_flag);
    };
    class Window{
        private:

            GLFWwindow* window;
            ImGuiIO* io;
            ImGuiStyle* style;
            ImVec4 clear_color;

            unsigned int subwindow_count;
            SubWindow* subwindows;

            bool is_setedup;
            UIStyle choosed_ui_style;
            bool is_showing;
            bool is_minimized;
            bool is_process_minimized;

            InputServer input_server;
            

            void Setup(ImVec2 dim, std::string title, ImGuiConfigFlags flags, UIStyle ui_style);
            bool ProcessInput();
            virtual void Initiation();
            virtual void FrameLogic();
            virtual void GenerateFrame();
            void GenerateSubwindows(const char* sub_window_name, bool* subwindow_o_flag, ImGuiWindowFlags subwindow_flags, SubWindowResult (*func_ptr)(InputServer *, bool *));
            void RenderFrame();
        public:

            Window();
            Window(ImVec2 dim, std::string title=DEFAULT_TITLE, ImGuiConfigFlags flags=DEFAULT_FLAGS, UIStyle ui_style=DEFAULT_UI_STYLE);
            Window(const Window &origin);
            InputServer* GetInputServer();
            int Launch();
            int AddSubwindow(std::string title, bool* open_flag, ImGuiWindowFlags flags, SubWindowResult (*ptr)(InputServer* io, bool *open_flag));
            ~Window();

            Window operator = (const Window &origin);

    };

    
    static void glfw_error_callback(int error, const char* description);

}

#endif