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

    
    
    


    /**
     * @brief Class for processing user input
     *
     */
    class InputServer{
        public:
            /**
             * @brief Return codes for Input server
             *
             */
            enum class InputServerRetCodes: int{
                /**
                 * @brief Success
                 *
                 */
                OK=0,
                /**
                 * @brief Attempt to call function on not properly setuped server
                 *
                 */
                INPUT_SERVER_NOT_READY=1,
                /**
                 * @brief Attempt to add event/group on locked server
                 *
                 */
                INPUT_SERVER_LOCKED=2,
                /**
                 * @brief Target group not found
                 *
                 */
                GROUP_NOT_FOUND=3,
                /**
                 * @brief Targt event not found
                 *
                 */
                EVENT_NOT_FOUND=4,
                /**
                 * @brief Attempt to check events on empty group
                 *
                 */
                CURRENT_GROUP_EMPTY=5,
                /**
                 * @brief Attempt to check events without active group
                 *
                 */
                NO_ACTIVE_GROUP=6,
                /**
                 * @brief Attempt to create group without a name
                 *
                 */
                EMPTY_GROUP_NAME=7,
                /**
                 * @brief Attempt to create group with existing name
                 *
                 */
                GROUP_ALREADY_EXISTS=8,
                /**
                 * @brief Attempt to create event with existing name
                 *
                 */
                EVENT_ALREADY_EXISTS=9,
                /**
                 * @brief Attmept to store callback id in not null ptr
                 *
                 */
                NOT_NULL_PTR=10
            };


            /**
             * @brief Types of user input
             *
             */
            enum class InputType{
                /**
                 * @brief Event Called when key pressed
                 *
                 */
                PRESS=0,
                /**
                 * @brief Event Called every frame while key pressed
                 *
                 */
                HOLD=1,
                /**
                 * @brief Event called when key released
                 *
                 */
                RELEASE=2,
                /**
                 * @brief Event called every frame while key is not pressed
                 *
                 */
                NONE=3
            };

            /**
             * @brief Result of input callback
             *
             */
            enum class InputEventResult{
                /**
                 * @brief Event succesfully worked
                 *
                 */
                SUCCESS=0,
                /**
                 * @brief Error apeared while processing
                 *
                 */
                DROPPED=1
            };

            /**
             * @brief Holder for key modifiers
             *
             */
            struct Modifiers{

                /**
                 * @brief Modifier constructor
                 *
                 * @param[in] ctrl Is require Ctrl
                 * @param[in] shift Is require Shift
                 * @param[in] alt Is require Alt
                 * @param[in] super Is require Win
                 */
                Modifiers(bool ctrl=false, bool shift=false, bool alt=false, bool super=false);

                /**
                 * @brief Is require Ctrl
                 *
                 */
                bool is_ctrl;
                /**
                 * @brief Is require Shift
                 *
                 */
                bool is_shift;
                /**
                 * @brief Is require Alt
                 *
                 */
                bool is_alt;
                /**
                 * @brief Is require Win
                 *
                 */
                bool is_super;
            };

            /**
             * @brief Represents full info about input event
             *
             */
            struct InputEvent{

                /**
                 * @brief Default event constructor
                 *
                 * @param[in] title Display name of the event
                 * @param[in] key Expected key for event
                 * @param[in] calb_id id of callback function in @ref Window
                 * @param[in] mods Modifiers for input event @ref Modifiers
                 * @param[in] expected_type Expected input type @ref InputType
                 */
                InputEvent(const char* title="", ImGuiKey key=ImGuiKey_None, unsigned int calb_id=0, Modifiers mods=Modifiers(), InputType expected_type=InputType::PRESS);

                /**
                 * @brief id of callback function in @ref Window
                 *
                 */
                unsigned int id;
                /**
                 * @brief Display name of the event
                 *
                 */
                const char* display_name;
                /**
                 * @brief Expected key for event
                 *
                 */
                ImGuiKey key_id;
                /**
                 * @brief Modifiers for input event @ref Modifiers
                 *
                 */
                Modifiers modifiers;
                /**
                 * @brief Expected input type @ref InputType
                 *
                 */
                InputType type;
            };

            /**
             * @brief Represents Input group (can be only 1 active group and "system" group)
             *
             */
            struct InputGroup{

                /**
                 * @brief Copy constructor for input group
                 *
                 * @param origin Source input group
                 *
                 * @warning content of "events" is not copied
                 */
                InputGroup(const InputGroup& origin);
                /**
                 * @brief Default constructor for system group
                 *
                 * @param[in] asigned_id display name of group
                 * @param[in] copied_events ptr to events array (if needed to copy)
                 * @param[in] copied_amount amount of copied events
                 */
                InputGroup(const char* asigned_id="", InputEvent* copied_events=nullptr, unsigned int copied_amount=0);

                /**
                 * @brief Copy operator for Input group
                 *
                 * @param origin Source of copy
                 * @return ACD::InputServer::InputGroup (Copied group)
                 *
                 *
                 * @warning content of "events" is not copied
                 */
                InputGroup operator =(const InputGroup& origin);

                /**
                 * @brief Display name for group
                 *
                 */
                const char* id;
                /**
                 * @brief array of group @ref InputEvent "events"
                 *
                 */
                InputEvent* events;
                /**
                 * @brief Amount of registered input events
                 *
                 */
                unsigned int events_amount;


            };

        private:

            bool is_ready;
            bool is_locked;
            ImGuiIO* io;
            InputGroup system_group;
            InputGroup* active_group;
            std::map<const char* , InputGroup, ACD::PtrProcessing::CompareStrings>* groups;

            ImVec2 last_mouse_pos;

            ImGuiKey last_frame_keys[INPUT_KEY_BUFFER];
            unsigned int last_frame_keys_amount;
            ImGuiKey this_frame_keys[INPUT_KEY_BUFFER];
            unsigned int this_frame_keys_amount;

            InputType CheckInput(InputEvent& event);
            InputServerRetCodes AddSystemEvent(InputEvent event);
            void ReadInputs();

        public:

            /**
             * @brief Default constructor for input server
             *
             */
            InputServer();

            /**
             * @brief Constructor to bound ImGuiIo to input server
             *
             * @param[in] new_io Boundable io
             */
            InputServer(ImGuiIO* new_io);
            /**
             * @brief CopyConstructor for InputServer
             *
             * @param[in] origin source InputServer
             *
             * @warning groups and events copied only by pointers
             */
            InputServer(const InputServer &origin);
            /**
             * @brief Provides info about activated events since last frame
             *
             * @param[out] events pointer to array, where store activated ids
             * @param[out] events_amount pointer to store amount of active events
             * @return ACD::InputServer::InputServerRetCodes @ref InputServerRetCodes "Error code"
             *
             * @warning events must be nullptr
             */
            InputServerRetCodes PollInputs(int** events, int* events_amount);
            /**
             * @brief Manualy sets io of InputServer
             *
             * @param[in] new_io new ImGuiIO
             */
            void SetIO(ImGuiIO* new_io);
            /**
             * @brief Returns current io
             *
             * @return ImGuiIO*
             */
            ImGuiIO* GetIO();
            /**
             * @brief Returns current global mouse position
             *
             * @return ImVec2
             */
            ImVec2 GetMousePos();
            /**
             * @brief Returns delta of mouse position since last frame
             *
             * @return ImVec2
             */
            ImVec2 GetMouseDelta();
            /**
             * @brief Prevent InputServer from adding new events and groups
             *
             */
            void Lock();
            /**
             * @brief Adds new input @ref InputGroup "group" to InputServer
             *
             * @param[in] name Name of new group
             * @return ACD::InputServer::InputServerRetCodes @ref InputServerRetCodes "Error code"
             *
             */
            InputServerRetCodes AddGroup(const char* name);
            /**
             * @brief Switch current input @ref InputGroup "group"
             *
             * @param[in] new_group_name name of new input @ref InputGroup "group"
             * @return ACD::InputServer::InputServerRetCodes @ref InputServerRetCodes "Error code"
             *
             */
            InputServerRetCodes SwitchGroup(const char* new_group_name);
            /**
             * @brief Add @ref InputEvent "event" to provided @ref InputGroup "group"
             *
             * @param[in] event new @ref InputEvent "input event"
             * @param[in] group_name Name of destination @ref InputGroup "group" (Leave blank to add to "system" group)
             * @return ACD::InputServer::InputServerRetCodes @ref InputServerRetCodes "Error code"
             *
             */
            InputServerRetCodes AddEvent(InputEvent event, const char* group_name="");
            /**
             * @brief Rebind default input to new keys
             *
             * @param[in] event_name destination @ref InputEvent "event"
             * @param[in] group_name destination @ref InputGroup "group"
             * @return ACD::InputServer::InputServerRetCodes @ref InputServerRetCodes "Error code"
             */
            InputServerRetCodes RebindEvent(const char* event_name, const char* group_name);
            /**
             * @brief Clears data from InputServer
             *
             */
            void StopInputServer();
            ~InputServer();

            /**
            * @brief Copy operator for InputServer
            *
            * @param[in] origin source InputServer
            * @return Copied InputServer
            *
            *
            * @warning groups and events copied only by pointers
            */
            InputServer operator = (const InputServer &origin);

    };

}

#endif
