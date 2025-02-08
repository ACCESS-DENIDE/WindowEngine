#ifndef INPUTSERVER_CLASS
#define INPUTSERVER_CLASS

#include <map>
#include <vector>

#define INPUT_KEY_BUFFER 32

#include "../../ImGui/imgui/imgui.h"
#include "../../ImGui/backend/imgui_impl_glfw.h"
#include "../../ImGui/backend/imgui_impl_opengl2.h"
#include "../../ImGui/GLFW/Source/include/GLFW/glfw3.h"

#include "../../SimpleLogger/SimpleLogger.hpp"

#include "../../SmalFuncs/SmalFuncs.hpp"


namespace ACD{

    
    
    
    enum class InputServerRetCodes: int{
        SUCCESS=0,
        INPUT_SERVER_NOT_READY=1,
        INPUT_SERVER_LOCKED=2,
        GROUP_NOT_FOUND=3,
        EVENT_NOT_FOUND=4,
        CURRENT_GROUP_EMPTY=5,
        NO_ACTIVE_GROUP=6,
        EMPTY_GROUP_NAME=7,
        GROUP_ALREADY_EXISTS=8,
        EVENT_ALREADY_EXISTS=9,
        NOT_NULL_PTR=10
    };

    enum class InputType{
        PRESS=0,
        HOLD=1,
        RELEASE=2,
        NONE=3
    };

    enum class InputEventResult{
        SUCCESS=0,
        DROPPED=1
    };

    struct Modifiers{

        Modifiers(bool ctrl=false, bool shift=false, bool alt=false, bool super=false): is_ctrl(ctrl), is_shift(shift), is_alt(alt), is_super(super){};

        bool is_ctrl;
        bool is_shift;
        bool is_alt;
        bool is_super;
    };

    struct InputEvent{
        
        unsigned int id;
        const char* display_name;
        ImGuiKey key_id;
        Modifiers modifiers;
        InputType type;
    };

    struct InputGroup{
        
        unsigned int id;
        InputEvent* events;
        unsigned int events_amount;

    };

    class InputServer{
        private:

            bool is_ready;
            bool is_locked;
            ImGuiIO* io;
            InputGroup system_group;
            InputGroup* active_group;
            std::map<const char* , InputGroup, ACD::cmp_str> groups;

            ImVec2 last_mouse_pos;

            ImGuiKey last_frame_keys[INPUT_KEY_BUFFER];
            unsigned int last_frame_keys_amount;
            ImGuiKey this_frame_keys[INPUT_KEY_BUFFER];
            unsigned int this_frame_keys_amount;

            InputType CheckInput(InputEvent& event);
            int AddSystemEvent(InputEvent event);
            void ReadInputs();

        public:

            InputServer();
            InputServer(ImGuiIO* new_io);
            InputServer(const InputServer &origin);
            int PollInputs(int** events, int* events_amount);
            void SetIO(ImGuiIO* new_io);
            ImGuiIO* GetIO();
            ImVec2 GetMousePos();
            ImVec2 GetMouseDelta();
            void Lock();
            int AddGroup(const char* name);
            int SwitchGroup(const char* new_group_name);
            int AddEvent(InputEvent event, const char* group_name="");
            int RebindEvent(const char* event_name, const char* group_name);
            ~InputServer();

            InputServer operator = (const InputServer &origin);

    };

}

#endif