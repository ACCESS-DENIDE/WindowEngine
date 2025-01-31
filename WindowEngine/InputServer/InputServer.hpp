#ifndef INPUTSERVER_CLASS
#define INPUTSERVER_CLASS


#include "../../ImGui/imgui/imgui.h"
#include "../../ImGui/backend/imgui_impl_glfw.h"
#include "../../ImGui/backend/imgui_impl_opengl2.h"
#include "../../ImGui/GLFW/glfw3.h"

#include "../../SimpleLogger/SimpleLogger.hpp"


namespace ACD{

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

    struct InputEvent{
        InputEventResult (*callback)();
        const char* display_name;
        unsigned int key_id;
        int modifiers;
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
            ImGuiIO* io;
            ImVec2 last_mouse_pos;
            InputGroup active_group;
            InputGroup* groups;
            unsigned int groups_amount; 

            InputType CheckInput(InputEvent& event);

        public:

            InputServer();
            InputServer(ImGuiIO* new_io);
            InputServer(const InputServer &origin);
            void PollInputs();
            void SetIO(ImGuiIO* new_io);
            ImGuiIO* GetIO();
            ImVec2 GetMousePos();
            ImVec2 GetMouseDelta();
            ~InputServer();

            InputServer operator = (const InputServer &origin);

    };

}

#endif