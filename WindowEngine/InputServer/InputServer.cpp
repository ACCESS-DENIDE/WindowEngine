#include "InputServer.hpp"

ACD::InputType ACD::InputServer::CheckInput(InputEvent &event)
{
    int is_this_frame=BinarySearch(this_frame_keys, this_frame_keys_amount, event.key_id);
    int is_last_frame=BinarySearch(last_frame_keys, last_frame_keys_amount, event.key_id);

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

int ACD::InputServer::AddSystemEvent(InputEvent event)
{
    for(int i=0; i<system_group.events_amount; i++){
        if(!(strcmp(system_group.events[i].display_name, event.display_name))){
            s_log.Log("Event " + std::string(event.display_name) + " already exists in system group", LoggingLevel::ERR, "InputServer");
            return int(InputServerRetCodes::EVENT_ALREADY_EXISTS);
        }
    }
    
    if(system_group.events_amount==0){
        system_group.events_amount=1;
        system_group.events=new("System event") InputEvent[system_group.events_amount];
        system_group.events[0]=event;
        return int(InputServerRetCodes::SUCCESS);
    }

    InputEvent* temp=new("System events") InputEvent[system_group.events_amount+1];
    for(int i=0; i<system_group.events_amount; i++){
        temp[i]=system_group.events[i];
    }

    temp[system_group.events_amount]=event;
    system_group.events_amount++;
    delete [] system_group.events;
    system_group.events=temp;
    return int(InputServerRetCodes::SUCCESS);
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
    groups.clear();
    active_group=nullptr;
    is_locked=false;

    system_group.events_amount=0;
    system_group.events=nullptr;
    system_group.id=-1;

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
    groups.clear();
    active_group=nullptr;
    is_locked=false;

    system_group.events_amount=0;
    system_group.events=nullptr;
    system_group.id=-1;
    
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
    int active_group_id;
    this->io=origin.io;
    this->is_ready=origin.is_ready;
    if(origin.active_group==nullptr){
        this->active_group=nullptr;
        active_group_id=-1;
    }
    else{
        active_group_id=origin.active_group->id;
    }
    this->is_locked=origin.is_locked;

    

    for(std::map<const char *, InputGroup>::const_iterator it = origin.groups.begin(); it!=origin.groups.end(); it++){
        InputGroup temp;
        InputGroup source=it->second;
        temp.id=source.id;
        temp.events=nullptr;

        
        ACD::CopyPtr(source.events, source.events_amount, &temp.events, &temp.events_amount, "Copied system events");

        this->groups.insert(std::pair<const char*, InputGroup> (it->first, temp));
        if(active_group_id==it->second.id){
            this->active_group=&this->groups.end()->second;
        }
    }



    this->system_group.events_amount=origin.system_group.events_amount;
    this->system_group.events=nullptr;
    ACD::CopyPtr(origin.system_group.events, origin.system_group.events_amount, &this->system_group.events, &this->system_group.events_amount, "Copied system events");
    this->system_group.id=origin.system_group.id;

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

    int active_group_id;
    this->io=origin.io;
    this->is_ready=origin.is_ready;
    if(origin.active_group==nullptr){
        this->active_group=nullptr;
        active_group_id=-1;
    }
    else{
        active_group_id=origin.active_group->id;
    }
    this->is_locked=origin.is_locked;

    if(this->groups.size()>0){
        for(std::map<const char*, InputGroup>::iterator it = this->groups.begin(); it!=this->groups.end(); it++){
            if(it->second.events!=nullptr){
                delete [] it->second.events;
                it->second.events=nullptr;
            }
        }
        this->groups.clear();
    }

    for(std::map<const char*, InputGroup>::const_iterator it = origin.groups.begin(); it!=origin.groups.end(); it++){
        InputGroup temp;
        InputGroup source=it->second;
        temp.id=source.id;
        temp.events=nullptr;

        
        ACD::CopyPtr(source.events, source.events_amount, &temp.events, &temp.events_amount, "Copied group events");

        this->groups.insert(std::pair<const char*, InputGroup> (it->first, temp));
        if(active_group_id==it->second.id){
            this->active_group=&this->groups.end()->second;
        }
    }



    this->system_group.events_amount=origin.system_group.events_amount;
    if(system_group.events!=nullptr){
        delete [] this->system_group.events;
        this->system_group.events=nullptr;
    }
    ACD::CopyPtr(origin.system_group.events, origin.system_group.events_amount, &this->system_group.events, &this->system_group.events_amount, "Copied system events");
    this->system_group.id=origin.system_group.id;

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

int ACD::InputServer::PollInputs(int** events, int* events_amount)
{   
    
    if(is_ready==false){
        s_log.Log("InputServer is not ready", LoggingLevel::ERR, "InputServer");
        return int(InputServerRetCodes::INPUT_SERVER_NOT_READY);
    }

    ReadInputs();
    std::vector<int> temp_events;
    temp_events.clear();
    temp_events.reserve(10);

    if((*events)!=nullptr){
        s_log.Log("Events array is not null", LoggingLevel::ERR, "InputServer");
        return int(InputServerRetCodes::NOT_NULL_PTR);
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
        return int(InputServerRetCodes::NO_ACTIVE_GROUP);
    }
    return int(InputServerRetCodes::SUCCESS);
    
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
    if(groups.size()==0){
        s_log.Log("InputServer has no groups", LoggingLevel::ERR, "InputServer");
    }
}

int ACD::InputServer::AddGroup(const char* name)
{
    if(is_locked==true){
        s_log.Log("InputServer is locked", LoggingLevel::ERR, "InputServer");
        return int(InputServerRetCodes::INPUT_SERVER_LOCKED);
    }

    if(name==""){
        s_log.Log("Group name cannot be empty", LoggingLevel::ERR, "InputServer");
        return int(InputServerRetCodes::EMPTY_GROUP_NAME);
    }

    if(groups.find(name)!=groups.end()){
        s_log.Log("Group " + std::string(name) + "  already exists", LoggingLevel::ERR, "InputServer");
        return int(InputServerRetCodes::GROUP_ALREADY_EXISTS);
    }

    InputGroup temp;
    temp.id=groups.size();
    temp.events_amount=0;
    temp.events=nullptr;

    groups.insert(std::pair<const char *, InputGroup> (name, temp));

    return int(InputServerRetCodes::SUCCESS);
}

int ACD::InputServer::SwitchGroup(const char *new_group_name)
{
    if(groups.find(new_group_name)==groups.end()){
        s_log.Log("Group " + std::string(new_group_name) + " does not exist, switch failed", LoggingLevel::ERR, "InputServer");
        return int(InputServerRetCodes::GROUP_NOT_FOUND);
    }

    active_group=&groups[new_group_name];
    return int(InputServerRetCodes::SUCCESS);
}

int ACD::InputServer::AddEvent(InputEvent event, const char* group_name)
{   
    if(is_locked==true){
        s_log.Log("InputServer is locked", LoggingLevel::ERR, "InputServer");
        return int(InputServerRetCodes::INPUT_SERVER_LOCKED);
    }

    if(group_name[0]=='\0'){
        return AddSystemEvent(event);
    }

    if(groups.find(group_name)==groups.end()){
        s_log.Log("Group " + std::string(group_name) + " does not exist", LoggingLevel::ERR, "InputServer");
        return int(InputServerRetCodes::GROUP_NOT_FOUND);
    }

    for(int i=0; i<groups[group_name].events_amount; i++){
        if(!(strcmp(groups[group_name].events[i].display_name, event.display_name))){
            s_log.Log("Event " + std::string(event.display_name) + " already exists in group " + group_name, LoggingLevel::ERR, "InputServer");
            return int(InputServerRetCodes::EVENT_ALREADY_EXISTS);
        }
    }

    if(groups[group_name].events_amount==0){
        groups[group_name].events_amount=1;
        groups[group_name].events=new("Group input event") InputEvent[groups[group_name].events_amount];
        groups[group_name].events[0]=event;
        return int(InputServerRetCodes::SUCCESS);
    }

    InputEvent* temp=new("Group input events") InputEvent[groups[group_name].events_amount+1];
    for(int i=0; i<groups[group_name].events_amount; i++){
        temp[i]=groups[group_name].events[i];
    }
    temp[groups[group_name].events_amount]=event;
    groups[group_name].events_amount++;
    delete [] groups[group_name].events;
    groups[group_name].events=temp;
    return int(InputServerRetCodes::SUCCESS);
}

ACD::InputServer::~InputServer()
{
    for(std::map<const char*, InputGroup>::const_iterator it = groups.begin(); it!=groups.end(); it++){
    
        delete [] it->second.events;

    }

    if(system_group.events!=nullptr){
        delete [] system_group.events;
    }
    
}

