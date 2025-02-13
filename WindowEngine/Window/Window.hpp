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






namespace ACD{


    /**
     * @brief Main window of app class
     *
     */
    class Window{

        public:
            /**
             * @brief UI colloring style
             *
             */
            enum class UIStyle{
                /**
                 * @brief Dark style
                 *
                 */
                Dark=0,
                /**
                 * @brief Classic ImGui Style
                 *
                 */
                Classic=1,
                /**
                 * @brief Light Mode
                 *
                 */
                Light=2
            };

            /**
             * @brief Sellected window platform
             *
             */
            enum class WindowManager{
                /**
                 * @brief Any avalible platform
                 *
                 */
                ANY=0,
                /**
                 * @brief Windows draw platform
                 *
                 */
                WIN_32=1,
                /**
                 * @brief Wayland draw platform
                 *
                 *
                 */
                WAYLAND=2,
                /**
                 * @brief X11 Draw platform
                 *
                 */
                X11=3,
                /**
                 * @brief Cocoa draw platform
                 *
                 */
                COCOA=4,
                /**
                 * @brief Undefined platform
                 *
                 */
                UNDEF=5
            };

            /**
             * @brief Result of subwindow draw
             *
             */
            enum class SubWindowResult{
                /**
                 * @brief Success
                 *
                 */
                OK=0,
                /**
                 * @brief Warning log in subwindow draw
                 *
                 */
                WARN=1,
                /**
                 * @brief Critical error on subwindow draw
                 *
                 */
                CRIT=2
            };

            /**
             * @brief Window Error codes
             *
             */
            enum class WindowRetCodes{
                /**
                 * @brief Success
                 *
                 */
                OK=0,
                /**
                 * @brief Error of GLFW backend
                 *
                 */
                GLFW_ERROR=1,
                /**
                 * @brief Attempt to launch class without proper preparation
                 *
                 */
                NOT_READY=2,
                /**
                 * @brief Attempt to draw hidden window
                 *
                 */
                HIDDEN=3
            };

            /**
             * @brief Container for subwindow data
             *
             */
            struct SubWindow{
                /**
                 * @brief Title of subwindow
                 *
                 */
                const char* title;
                /**
                 * @brief Showing flag
                 *
                 */
                bool* is_open;
                /**
                 * @brief ImGuiWindowFlags of subwindow
                 *
                 */
                ImGuiWindowFlags flags;
                /**
                 * @brief Pointer to draw function
                 *
                 */
                SubWindowResult (*ptr)(InputServer* io, bool *open_flag);
            };

            /**
             * @brief Types of input callback source
             *
             */
            enum class InputCallbackType:bool{
                /**
                 * @brief Callback take place in class namespace
                 *
                 */
                INTERNAL=0,
                /**
                 * @brief Callback take place outside of class namespace
                 *
                 */
                EXTERNAL=1
            };

            /**
             * @brief Container for input callback
             *
             */
            struct InputCalback{
                InputServer::InputEventResult (*ptr_internal)(void* owner);
                InputServer::InputEventResult (*ptr_external)();
                InputCallbackType mode;
            };

            /**
             * @brief Window defaults
             *
             */
            struct WindowDefaults{
                /**
                 * @brief Default window size
                 *
                 */
                static const ImVec2 DEFAULT_DIMENSINOS;
                /**
                 * @brief Default window titleenum class
                 *
                 */
                static const char* DEFAULT_TITLE;
                /**
                 * @brief Default window flags
                 *
                 */
                static const ImGuiConfigFlags DEFAULT_FLAGS=(ImGuiConfigFlags_NavEnableKeyboard|ImGuiConfigFlags_NavEnableGamepad|ImGuiConfigFlags_DockingEnable|ImGuiConfigFlags_ViewportsEnable);
                /**
                 * @brief Default window stule
                 *
                 */
                static const Window::UIStyle DEFAULT_UI_STYLE=Window::UIStyle::Dark;
                /**
                 * @brief Default window platform
                 *
                 */
                static const Window::WindowManager DEFAULT_WINDOW_MANAGER=Window::WindowManager::ANY;
            };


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
            


            WindowRetCodes Setup(ImVec2 dim, const char* title, ImGuiConfigFlags flags, UIStyle ui_style, WindowManager manager);
            bool ProcessInput();
            virtual void Initiation();
            virtual void FrameLogic();
            virtual void GenerateFrame();
            void GenerateSubwindows(const char* sub_window_name, bool* subwindow_o_flag, ImGuiWindowFlags subwindow_flags, SubWindowResult (*func_ptr)(InputServer *, bool *));
            void RenderFrame();
            static InputServer::InputEventResult SwitchProfiler(void* owner);

        protected:
            /**
             * @brief Adds internal Input callback
             *
             * @param[in] event_name Displayname of event
             * @param[in] key expected key for event
             * @param[in] modifiers event modifiers
             * @param[in] type event input type
             * @param[in] callback event callback
             * @param[in] group_name Target group (leave blank to add to "system")
             * @return @ref ACD::InputServer::InputServerRetCodes "Error codes"
             */
            InputServer::InputServerRetCodes AddInputEvent(const char* event_name, ImGuiKey key, InputServer::Modifiers modifiers, InputServer::InputType type, InputServer::InputEventResult(*callback)(void* owner), const char* group_name="");

        public:

            /**
             * @brief Constructor with @ref WindowDefaults "default" parametrs
             *
             */
            Window();
            /**
             * @brief Constructor with userdefined parametrs
             *
             * @param[in] dim size of window
             * @param[in] title title of the window
             * @param[in] flags window flags
             * @param[in] ui_style window style
             * @param[in] manager window platform
             */
            Window(ImVec2 dim, const char* title=WindowDefaults::DEFAULT_TITLE, ImGuiConfigFlags flags=WindowDefaults::DEFAULT_FLAGS, UIStyle ui_style=WindowDefaults::DEFAULT_UI_STYLE, WindowManager manager=WindowDefaults::DEFAULT_WINDOW_MANAGER);
            /**
             * @brief Copy constructor for window
             *
             * @param[in] origin source window
             */
            Window(const Window &origin);
            /**
             * @brief Provides @ref InputServer  of this window
             *
             * @return ACD::InputServer* (Reference to server)
             */
            InputServer* GetInputServer();
            /**
             * @brief Launch window internal logic
             *
             * @return @ref WindowRetCodes "Error codes"
             */
            WindowRetCodes Launch();
            /**
             * @brief Register new subwindow tto window
             *
             * @param[in] title Subwindow title
             * @param[in] open_flag Pointer to open_flag of window
             * @param[in] flags Subwindow flags
             * @param[in] ptr Pointer to draw function
             * @return @ref WindowRetCodes "Error codes"
             */
            WindowRetCodes AddSubwindow(const char* title, bool* open_flag, ImGuiWindowFlags flags, SubWindowResult (*ptr)(InputServer* io, bool *open_flag));
            /**
             * @brief Register new input event for this window
             *
             * @param[in] event_name Event display name
             * @param[in] key event activation key
             * @param[in] modifiers Event @ref ACD::InputServer::Modifiers "modifiers"
             * @param[in] type Event type
             * @param[in] callback Event callback
             * @param[in] group_name Event target group (Leave blank to set to "system")
             * @return @ref ACD::InputServer::InputServerRetCodes "Error codes"
             */
            InputServer::InputServerRetCodes AddInputEvent(const char* event_name, ImGuiKey key, InputServer::Modifiers modifiers, InputServer::InputType type, InputServer::InputEventResult(*callback)(), const char* group_name="");
            /**
             * @brief Add new InputGroup to window
             *
             * @param[in] group_name Display name of window
             * @return @ref ACD::InputServer::InputServerRetCodes "Error codes"
             */
            InputServer::InputServerRetCodes AddInputGroup(const char* group_name);
            ~Window();

            /**
             * @brief Copy operator for window
             *
             * @param[in] origin Source window
             * @return Copied window
             */
            Window operator = (const Window &origin);

    };




    

    static void glfw_error_callback(int error, const char* description);

}

#endif
