#ifndef WINDOW_CLASS
#define WINDOW_CLASS


#include "../../ImGui/imgui/imgui.h"
#include "../../ImGui/backend/imgui_impl_glfw.h"
#include "../../ImGui/backend/imgui_impl_opengl2.h"
#include "../../ImGui/GLFW/Source/include/GLFW/glfw3.h"

#include "../InputServer/InputServer.hpp"

#include "../../SmalFuncs/SmalFuncs.hpp"

#include "../../Profiler/Profiler.hpp"

#define IS_SHOW_DEMOWINDOW false
#define DEFAULT_BACKGROUND_COLOR ImVec4(0.45f, 0.55f, 0.60f, 1.00f)

#define DEFAULT_DIMENSINOS ImVec2(1280, 720)
#define DEFAULT_TITLE "Window"
#define DEFAULT_FLAGS ImGuiConfigFlags_NavEnableKeyboard|ImGuiConfigFlags_NavEnableGamepad|ImGuiConfigFlags_DockingEnable|ImGuiConfigFlags_ViewportsEnable
#define DEFAULT_UI_STYLE ACD::UIStyle::Dark


namespace ACD{

    enum class WindowRetCodes{
        SUCCESS=0,
        GLFW_ERROR=1,
        NOT_READY=2,
        HIDDEN=3
    };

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
        const char* title;
        bool* is_open;
        ImGuiWindowFlags flags;
        SubWindowResult (*ptr)(InputServer* io, bool *open_flag);
    };

    enum class InputCallbackType:bool{
        INTERNAL=0,
        EXTERNAL=1
    };

    struct InputCalback{
        InputEventResult (*ptr_internal)(void* owner);
        InputEventResult (*ptr_external)();
        InputCallbackType mode;
    };

    class Window{
        private:

            GLFWwindow* window;
            ImGuiIO* io;
            ImGuiStyle* style;
            ImVec4 clear_color;

            unsigned int subwindow_count;
            SubWindow* subwindows;

            bool is_ready;
            UIStyle choosen_ui_style;
            bool is_showing;
            bool is_minimized;
            bool is_process_minimized;

            InputServer input_server;

            InputCalback *registered_clabacks;
            unsigned int registered_clabacks_amount;    

            Profiler my_profiler;
            bool is_show_profiler;

            bool send_warning;
            


            int Setup(ImVec2 dim, const char* title, ImGuiConfigFlags flags, UIStyle ui_style);
            bool ProcessInput();
            virtual void Initiation();
            virtual void FrameLogic();
            virtual void GenerateFrame();
            void GenerateSubwindows(const char* sub_window_name, bool* subwindow_o_flag, ImGuiWindowFlags subwindow_flags, SubWindowResult (*func_ptr)(InputServer *, bool *));
            void RenderFrame();
            static InputEventResult SwitchProfiler(void* owner);


        public:

            Window();
            Window(ImVec2 dim, const char* title=DEFAULT_TITLE, ImGuiConfigFlags flags=DEFAULT_FLAGS, UIStyle ui_style=DEFAULT_UI_STYLE);
            Window(const Window &origin);
            InputServer* GetInputServer();
            int Launch();
            int AddSubwindow(const char* title, bool* open_flag, ImGuiWindowFlags flags, SubWindowResult (*ptr)(InputServer* io, bool *open_flag));
            int AddInputEvent(const char* event_name, ImGuiKey key, Modifiers modifiers, InputType type, InputEventResult(*callback)(void* owner), const char* group_name="");
            int AddInputEvent(const char* event_name, ImGuiKey key, Modifiers modifiers, InputType type, InputEventResult(*callback)(), const char* group_name="");
            int AddInputGroup(const char* group_name);
            ~Window();

            Window operator = (const Window &origin);

    };

    
    
    static void glfw_error_callback(int error, const char* description);

}

#endif