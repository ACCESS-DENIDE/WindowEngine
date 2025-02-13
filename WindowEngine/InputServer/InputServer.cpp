#include "InputServer.hpp"


ACD::InputServer::Modifiers::Modifiers(bool ctrl, bool shift, bool alt, bool super)
{
        is_ctrl=ctrl;
        is_shift=shift;
        is_alt=alt;
        is_super=super;
}


ACD::InputServer::InputEvent::InputEvent(const char* title, ImGuiKey key, unsigned int calb_id, Modifiers mods, InputType expected_type)
{
    id=calb_id;
    key_id=key;
    modifiers=mods;
    display_name=title;
    type=expected_type;

}

ACD::InputServer::InputGroup::InputGroup(const char* asigned_id, InputEvent* copied_events, unsigned int copied_amount)
{
    id=asigned_id;
    events=nullptr;
    events_amount=0;
    if(copied_events!=nullptr){
        PtrProcessing::CopyPtr(copied_events, copied_amount, &events, &events_amount, "Copied GroupEvents");
    }
}

ACD::InputServer::InputGroup::InputGroup(const InputGroup& origin)
{
    this->id=origin.id;
    this->events=origin.events;
    this->events_amount=origin.events_amount;
}


ACD::InputServer::InputGroup ACD::InputServer::InputGroup::operator=(const ACD::InputServer::InputGroup& origin)
{

    this->id=origin.id;
    this->events=origin.events;
    this->events_amount=origin.events_amount;

    return (*this);
}







ACD::InputServer::InputType ACD::InputServer::CheckInput(InputEvent &event)
{
    int is_this_frame=PtrProcessing::BinarySearch(this_frame_keys, this_frame_keys_amount, event.key_id);
    int is_last_frame=PtrProcessing::BinarySearch(last_frame_keys, last_frame_keys_amount, event.key_id);

    bool modifs=true;

    if(io->KeyCtrl!=event.modifiers.is_ctrl && event.key_id!=ImGuiKey_LeftCtrl && event.key_id!=ImGuiKey_RightCtrl){
        modifs=false;
    }
    if(io->KeyShift!=event.modifiers.is_shift && event.key_id!=ImGuiKey_LeftShift && event.key_id!=ImGuiKey_RightShift){
        modifs=false;
    }
    if(io->KeyAlt!=event.modifiers.is_alt && event.key_id!=ImGuiKey_LeftAlt && event.key_id!=ImGuiKey_RightAlt){
        modifs=false;
    }
    if(io->KeySuper!=event.modifiers.is_super && event.key_id!=ImGuiKey_LeftSuper && event.key_id!=ImGuiKey_RightSuper){
        modifs=false;
    }


    if(is_this_frame!=-1 && is_last_frame!=-1 && modifs){
        return InputType::HOLD;
    }else if(is_this_frame==-1 && is_last_frame!=-1 && modifs){
        return InputType::RELEASE;
    }else if(is_this_frame!=-1 && is_last_frame==-1 && modifs){
        return InputType::PRESS;
    }else{
        return InputType::NONE;
    }
}

ACD::InputServer::InputServerRetCodes ACD::InputServer::AddSystemEvent(InputEvent event)
{
    for(int i=0; i<system_group.events_amount; i++){
        if(!(strcmp(system_group.events[i].display_name, event.display_name))){
            s_log.Log("Event " + std::string(event.display_name) + " already exists in system group", Logger::LoggingLevel::ERR, "InputServer");
            return InputServerRetCodes::EVENT_ALREADY_EXISTS;
        }
    }
    
    PtrProcessing::AppendArray(&(system_group.events), event, &system_group.events_amount, "System Group");

    return InputServerRetCodes::SUCCESS;
}

bool IsLegacyNativeDupe(ImGuiKey) {
    return false;
}
void ACD::InputServer::ReadInputs()
{   
    ImGuiKey start_key = ImGuiKey_NamedKey_BEGIN;
    this_frame_keys_amount = 0;
    for (ImGuiKey key = start_key; key < ImGuiKey_NamedKey_END; key = (ImGuiKey)(key + 1)){
        if (IsLegacyNativeDupe(key) || !ImGui::IsKeyDown(key)) {
            continue;
        }
        this_frame_keys[this_frame_keys_amount] = key;
        this_frame_keys_amount++;
        if(this_frame_keys_amount==INPUT_KEY_BUFFER){
            return;
        }
    }
            
}


ACD::InputServer::InputServer()
{
    io=nullptr;
    is_ready=false;
    groups=nullptr;
    active_group=nullptr;
    is_locked=false;

    system_group=InputGroup("sys");

    last_mouse_pos=ImVec2(0, 0);

    last_frame_keys_amount=0;
    this_frame_keys_amount=0;

    for(int i=0; i<last_frame_keys_amount; i++){
        this->last_frame_keys[i]=ImGuiKey_None;
    }
    for(int i=0; i<this_frame_keys_amount; i++){
        this->this_frame_keys[i]=ImGuiKey_None;
    }
}

ACD::InputServer::InputServer(ImGuiIO *new_io)
{
    io=new_io;
    is_ready=true;
    groups=new("InputServerGroups") std::map<const char*, InputGroup, PtrProcessing::CompareStrings>;
    groups->clear();
    active_group=nullptr;
    is_locked=false;

    system_group=InputGroup("sys");
    
    last_mouse_pos=ImVec2(0, 0);

    last_frame_keys_amount=0;
    this_frame_keys_amount=0;

    for(int i=0; i<last_frame_keys_amount; i++){
        this->last_frame_keys[i]=ImGuiKey_None;
    }
    for(int i=0; i<this_frame_keys_amount; i++){
        this->this_frame_keys[i]=ImGuiKey_None;
    }

}

ACD::InputServer::InputServer(const InputServer &origin)
{   
    this->io=origin.io;
    this->is_ready=origin.is_ready;
    this->is_locked=origin.is_locked;

    
    this->groups=origin.groups;
    this->active_group=origin.active_group;




    this->system_group=origin.system_group;

    this->last_mouse_pos=origin.last_mouse_pos;
    this->last_frame_keys_amount=origin.last_frame_keys_amount;
    this->this_frame_keys_amount=origin.this_frame_keys_amount;

    for(int i=0; i<last_frame_keys_amount; i++){
        this->last_frame_keys[i]=origin.last_frame_keys[i];
    }
    for(int i=0; i<this_frame_keys_amount; i++){
        this->this_frame_keys[i]=origin.this_frame_keys[i];
    }

}

ACD::InputServer ACD::InputServer::operator=(const InputServer &origin)
{   
    if(this == &origin){
       return *this;
    }

    this->io=origin.io;
    this->is_ready=origin.is_ready;
    this->is_locked=origin.is_locked;

    if(this->groups!=nullptr){

        delete groups;
    }


    this->groups=origin.groups;
    this->active_group=origin.active_group;



    this->system_group=origin.system_group;

    this->last_mouse_pos=origin.last_mouse_pos;
    this->last_frame_keys_amount=origin.last_frame_keys_amount;
    this->this_frame_keys_amount=origin.this_frame_keys_amount;

    for(int i=0; i<last_frame_keys_amount; i++){
        this->last_frame_keys[i]=origin.last_frame_keys[i];
    }
    for(int i=0; i<this_frame_keys_amount; i++){
        this->this_frame_keys[i]=origin.this_frame_keys[i];
    }

    return *this;
}

ACD::InputServer::InputServerRetCodes ACD::InputServer::PollInputs(int** events, int* events_amount)
{   
    
    if(is_ready==false){
        s_log.Log("InputServer is not ready", Logger::LoggingLevel::ERR, "InputServer");
        return InputServerRetCodes::INPUT_SERVER_NOT_READY;
    }

    ReadInputs();
    std::vector<int> temp_events;
    temp_events.clear();
    temp_events.reserve(10);

    if((*events)!=nullptr){
        s_log.Log("Events array is not null", Logger::LoggingLevel::ERR, "InputServer");
        return InputServerRetCodes::NOT_NULL_PTR;
    }

    for(int i=0; i<system_group.events_amount; i++){
        if(system_group.events[i].type==CheckInput(system_group.events[i])){
            temp_events.push_back(system_group.events[i].id);
        }
    }

    if(active_group!=nullptr){
        for(int i=0; i<active_group->events_amount; i++){
            if(active_group->events[i].type==CheckInput(active_group->events[i])){
                temp_events.push_back(active_group->events[i].id);
            }
        }
    
    }

    

    for(int i=0; i<this_frame_keys_amount; i++){
        if(this_frame_keys[i]==ImGuiKey_None){
            continue;
        }
        last_frame_keys[i]=this_frame_keys[i];
    }
    last_frame_keys_amount=this_frame_keys_amount;

    *events_amount=temp_events.size();
    (*events)=new("Hited input events") int[*events_amount];
    for(int i=0; i<*events_amount; i++){
        events[0][i]=temp_events[i];
    }

    if(active_group==nullptr){
        return InputServerRetCodes::NO_ACTIVE_GROUP;
    }
    return InputServerRetCodes::SUCCESS;
    
}

void ACD::InputServer::SetIO(ImGuiIO *new_io)
{
    io=new_io;
    is_ready=true;
}

ImGuiIO *ACD::InputServer::GetIO()
{
    return io;
}

ImVec2 ACD::InputServer::GetMousePos()
{
    if(ImGui::IsMousePosValid()){
        last_mouse_pos=io->MousePos;
    }

    return last_mouse_pos;
}

ImVec2 ACD::InputServer::GetMouseDelta()
{
    return io->MouseDelta;
}

void ACD::InputServer::Lock()
{
    is_locked=true;
    if(groups->size()==0){
        s_log.Log("InputServer has no groups", Logger::LoggingLevel::ERR, "InputServer");
    }
}

ACD::InputServer::InputServerRetCodes ACD::InputServer::AddGroup(const char* name)
{
    if(is_locked==true){
        s_log.Log("InputServer is locked", Logger::LoggingLevel::ERR, "InputServer");
        return InputServerRetCodes::INPUT_SERVER_LOCKED;
    }

    if(PtrProcessing::CompareStrings::FullCompare(name, "")){
        s_log.Log("Group name cannot be empty", Logger::LoggingLevel::ERR, "InputServer");
        return InputServerRetCodes::EMPTY_GROUP_NAME;
    }

    if(groups->find(name)!=groups->end()){
        s_log.Log("Group " + std::string(name) + "  already exists", Logger::LoggingLevel::ERR, "InputServer");
        return InputServerRetCodes::GROUP_ALREADY_EXISTS;
    }

    (*groups)[name]=InputGroup(name);

    return InputServerRetCodes::SUCCESS;
}

ACD::InputServer::InputServerRetCodes ACD::InputServer::SwitchGroup(const char *new_group_name)
{
    if(groups->find(new_group_name)==groups->end()){
        s_log.Log("Group " + std::string(new_group_name) + " does not exist, switch failed", Logger::LoggingLevel::ERR, "InputServer");
        return InputServerRetCodes::GROUP_NOT_FOUND;
    }

    active_group=&((*groups)[new_group_name]);
    return InputServerRetCodes::SUCCESS;
}

ACD::InputServer::InputServerRetCodes ACD::InputServer::AddEvent(InputEvent event, const char* group_name)
{   
    if(is_locked==true){
        s_log.Log("InputServer is locked", Logger::LoggingLevel::ERR, "InputServer");
        return InputServerRetCodes::INPUT_SERVER_LOCKED;
    }

    if(group_name[0]=='\0'){
        return AddSystemEvent(event);
    }

    if(groups->find(group_name)==groups->end()){
        s_log.Log("Group " + std::string(group_name) + " does not exist", Logger::LoggingLevel::ERR, "InputServer");
        return InputServerRetCodes::GROUP_NOT_FOUND;
    }

    for(int i=0; i<(*groups)[group_name].events_amount; i++){
        if(!(strcmp((*groups)[group_name].events[i].display_name, event.display_name))){
            s_log.Log("Event " + std::string(event.display_name) + " already exists in group " + group_name, Logger::LoggingLevel::ERR, "InputServer");
            return InputServerRetCodes::EVENT_ALREADY_EXISTS;
        }
    }

    if((*groups)[group_name].events_amount==0){
        (*groups)[group_name].events_amount=1;
        (*groups)[group_name].events=new("Group input event") InputEvent[(*groups)[group_name].events_amount];
        (*groups)[group_name].events[0]=event;
        return InputServerRetCodes::SUCCESS;
    }

    InputEvent* temp=new("Group input events") InputEvent[(*groups)[group_name].events_amount+1];
    for(int i=0; i<(*groups)[group_name].events_amount; i++){
        temp[i]=(*groups)[group_name].events[i];
    }
    temp[(*groups)[group_name].events_amount]=event;
    (*groups)[group_name].events_amount++;
    delete [] (*groups)[group_name].events;
    (*groups)[group_name].events=temp;
    return InputServerRetCodes::SUCCESS;
}

void ACD::InputServer::StopInputServer()
{
    for(std::map<const char*, InputGroup>::const_iterator it = groups->begin(); it!=groups->end(); it++){

        delete [] it->second.events;

    }

    if(system_group.events!=nullptr){
        delete [] system_group.events;
    }
    (*groups).clear();

    delete groups;
}


ACD::InputServer::~InputServer()
{
    
}

